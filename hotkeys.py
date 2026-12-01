"""Global hotkeys (RegisterHotKey) on a dedicated message-loop thread."""

from __future__ import annotations

import ctypes
import threading
import time
from ctypes import wintypes

user32 = ctypes.WinDLL("user32", use_last_error=True)
kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)

WM_HOTKEY = 0x0312
WM_QUIT = 0x0012
MOD_NOREPEAT = 0x4000

user32.RegisterHotKey.argtypes = (wintypes.HWND, ctypes.c_int, wintypes.UINT, wintypes.UINT)
user32.RegisterHotKey.restype = wintypes.BOOL
user32.UnregisterHotKey.argtypes = (wintypes.HWND, ctypes.c_int)
user32.UnregisterHotKey.restype = wintypes.BOOL
user32.GetMessageW.argtypes = (ctypes.POINTER(wintypes.MSG), wintypes.HWND, wintypes.UINT, wintypes.UINT)
user32.GetMessageW.restype = wintypes.BOOL
user32.PostThreadMessageW.argtypes = (wintypes.DWORD, wintypes.UINT, wintypes.WPARAM, wintypes.LPARAM)
user32.PostThreadMessageW.restype = wintypes.BOOL
kernel32.GetCurrentThreadId.restype = wintypes.DWORD


class HotkeyManager:
    """Registers bare function keys and forwards them through ``emit``."""

    def __init__(self, emit):
        self._emit = emit
        self.ok: dict[int, str] = {}
        self._thread: threading.Thread | None = None
        self._thread_id = 0
        self._ready = threading.Event()

    def start(self, bindings: dict[int, str]) -> None:
        self._bindings = bindings
        self._thread = threading.Thread(target=self._loop, name="blurt-hotkeys", daemon=True)
        self._thread.start()
        self._ready.wait(1.5)

    def _loop(self) -> None:
        self._thread_id = kernel32.GetCurrentThreadId()
        ids: dict[int, str] = {}
        for vk, name in self._bindings.items():
            hotkey_id = 1000 + vk
            if user32.RegisterHotKey(None, hotkey_id, MOD_NOREPEAT, vk):
                self.ok[vk] = name
                ids[hotkey_id] = name
        self._ready.set()

        msg = wintypes.MSG()
        while True:
            result = user32.GetMessageW(ctypes.byref(msg), None, 0, 0)
            if result <= 0:
                break
            if msg.message == WM_HOTKEY:
                name = ids.get(int(msg.wParam))
                if name:
                    self._emit("hotkey", name)

    def stop(self) -> None:
        if self._thread_id:
            user32.PostThreadMessageW(self._thread_id, WM_QUIT, 0, 0)
        time.sleep(0.02)
