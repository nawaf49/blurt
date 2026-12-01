"""Blurt's keystroke engine.

Text is delivered with the Windows SendInput API, so it arrives the same way
a real keyboard sends it. No third-party packages are needed.

This module runs off the UI thread. It reports back through an
``emit(kind, payload)`` callback that is safe to call from any thread.
"""

from __future__ import annotations

import ctypes
import threading
import time
from ctypes import wintypes

import clipboard

user32 = ctypes.WinDLL("user32", use_last_error=True)

ULONG_PTR = wintypes.WPARAM

INPUT_KEYBOARD = 1
KEYEVENTF_KEYUP = 0x0002
KEYEVENTF_UNICODE = 0x0004

VK_TAB = 0x09
VK_RETURN = 0x0D
VK_CONTROL = 0x11
VK_V = 0x56

CHUNK_CHARS = 512

BLOCKED = (
    "Windows refused the keystrokes. If the target window runs as "
    "administrator, run Blurt as administrator too."
)


class MOUSEINPUT(ctypes.Structure):
    _fields_ = [
        ("dx", wintypes.LONG),
        ("dy", wintypes.LONG),
        ("mouseData", wintypes.DWORD),
        ("dwFlags", wintypes.DWORD),
        ("time", wintypes.DWORD),
        ("dwExtraInfo", ULONG_PTR),
    ]


class KEYBDINPUT(ctypes.Structure):
    _fields_ = [
        ("wVk", wintypes.WORD),
        ("wScan", wintypes.WORD),
        ("dwFlags", wintypes.DWORD),
        ("time", wintypes.DWORD),
        ("dwExtraInfo", ULONG_PTR),
    ]


class HARDWAREINPUT(ctypes.Structure):
    _fields_ = [
        ("uMsg", wintypes.DWORD),
        ("wParamL", wintypes.WORD),
        ("wParamH", wintypes.WORD),
    ]


class _Union(ctypes.Union):
    _fields_ = [("mi", MOUSEINPUT), ("ki", KEYBDINPUT), ("hi", HARDWAREINPUT)]


class INPUT(ctypes.Structure):
    _anonymous_ = ("u",)
    _fields_ = [("type", wintypes.DWORD), ("u", _Union)]


user32.SendInput.argtypes = (wintypes.UINT, ctypes.POINTER(INPUT), ctypes.c_int)
user32.SendInput.restype = wintypes.UINT


def _key(vk: int, flags: int = 0) -> INPUT:
    event = INPUT()
    event.type = INPUT_KEYBOARD
    event.u.ki = KEYBDINPUT(vk, 0, flags, 0, 0)
    return event


def _unicode(unit: int, flags: int = 0) -> INPUT:
    event = INPUT()
    event.type = INPUT_KEYBOARD
    event.u.ki = KEYBDINPUT(0, unit, KEYEVENTF_UNICODE | flags, 0, 0)
    return event


def _send(events: list[INPUT]) -> int:
    if not events:
        return 0
    count = len(events)
    array = (INPUT * count)(*events)
    sent = user32.SendInput(count, array, ctypes.sizeof(INPUT))
    if sent == 0:
        raise OSError(0, f"{BLOCKED} (error {ctypes.get_last_error()})")
    return sent


def _char_events(char: str) -> list[INPUT]:
    """Two or four SendInput events for one character."""
    if char in ("\n", "\r"):
        return [_key(VK_RETURN), _key(VK_RETURN, KEYEVENTF_KEYUP)]
    if char == "\t":
        return [_key(VK_TAB), _key(VK_TAB, KEYEVENTF_KEYUP)]

    events: list[INPUT] = []
    data = char.encode("utf-16-le")
    for index in range(0, len(data), 2):
        unit = int.from_bytes(data[index : index + 2], "little")
        events.append(_unicode(unit))
        events.append(_unicode(unit, KEYEVENTF_KEYUP))
    return events


def _events_for_text(text: str) -> list[INPUT]:
    events: list[INPUT] = []
    for char in text:
        events.extend(_char_events(char))
    return events


def _enter_events() -> list[INPUT]:
    return [_key(VK_RETURN), _key(VK_RETURN, KEYEVENTF_KEYUP)]


def _ctrl_v_events() -> list[INPUT]:
    return [
        _key(VK_CONTROL),
        _key(VK_V),
        _key(VK_V, KEYEVENTF_KEYUP),
        _key(VK_CONTROL, KEYEVENTF_KEYUP),
    ]


def _chunks(text: str, size: int):
    for start in range(0, len(text), size):
        yield text[start : start + size]


class TypingEngine:
    def __init__(self, emit):
        self._emit = emit
        self._stop = threading.Event()
        self._thread: threading.Thread | None = None
        self.running = False
        self._last_progress = 0.0

    # -- public -----------------------------------------------------------
    def start(
        self,
        text: str,
        *,
        loops: int = 1,
        infinite: bool = False,
        auto_enter: bool = False,
        paste_mode: bool = False,
        gap_ms: int = 0,
        handoff: float = 0.0,
    ) -> bool:
        if self.running:
            return False
        self._stop.clear()
        self.running = True
        self._last_progress = 0.0
        self._thread = threading.Thread(
            target=self._worker,
            args=(text, loops, infinite, auto_enter, paste_mode, gap_ms, handoff),
            name="blurt-typer",
            daemon=True,
        )
        self._thread.start()
        return True

    def stop(self) -> None:
        self._stop.set()

    # -- worker -----------------------------------------------------------
    def _worker(self, text, loops, infinite, auto_enter, paste_mode, gap_ms, handoff):
        try:
            if handoff:
                time.sleep(handoff)
            text = text.replace("\r\n", "\n").replace("\r", "\n")
            if paste_mode:
                self._paste(text, loops, infinite, auto_enter)
            else:
                self._type(text, loops, infinite, auto_enter, gap_ms)
        except Exception as exc:  # surfaced in the UI
            self._emit("error", str(exc))
        finally:
            self.running = False
            self._emit("idle", None)

    def _type(self, text, loops, infinite, auto_enter, gap_ms):
        started = time.perf_counter()
        total = len(text) * loops if (not infinite and loops > 0) else 0
        typed = 0
        passes = 0

        while not self._stop.is_set():
            passes += 1
            for chunk in _chunks(text, CHUNK_CHARS):
                if self._stop.is_set():
                    break
                if gap_ms:
                    for char in chunk:
                        if self._stop.is_set():
                            break
                        _send(_char_events(char))
                        typed += 1
                        self._report_progress(typed, total)
                        time.sleep(gap_ms / 1000.0)
                else:
                    _send(_events_for_text(chunk))
                    typed += len(chunk)
                    self._report_progress(typed, total)
            if auto_enter and not self._stop.is_set():
                _send(_enter_events())
            if not infinite and passes >= loops:
                break

        self._finish(started, typed, passes)

    def _paste(self, text, loops, infinite, auto_enter):
        started = time.perf_counter()
        original = ""
        try:
            original = clipboard.get_text()
        except Exception:
            pass

        total = len(text) * loops if (not infinite and loops > 0) else 0
        typed = 0
        passes = 0

        try:
            clipboard.set_text(text)
            time.sleep(0.05)
            while not self._stop.is_set():
                passes += 1
                _send(_ctrl_v_events())
                if auto_enter:
                    time.sleep(0.08)
                    _send(_enter_events())
                typed += len(text)
                self._report_progress(typed, total)
                time.sleep(0.12)
                if not infinite and passes >= loops:
                    break
        finally:
            if original:
                try:
                    clipboard.set_text(original)
                except Exception:
                    pass

        self._finish(started, typed, passes)

    def _report_progress(self, done: int, total: int) -> None:
        now = time.perf_counter()
        if now - self._last_progress < 0.04 and done < total:
            return
        self._last_progress = now
        self._emit("progress", (done / total) if total else 0.0)

    def _finish(self, started: float, typed: int, passes: int) -> None:
        elapsed = (time.perf_counter() - started) * 1000.0
        self._emit(
            "done",
            {
                "ms": round(elapsed),
                "chars": typed,
                "passes": passes,
                "stopped": self._stop.is_set(),
            },
        )
