"""Blurt - instant auto-typer for Windows."""

from __future__ import annotations

import ctypes
import os
import queue
import threading
import time
import tkinter as tk
from tkinter import ttk

import clipboard
import store
import theme
from engine import TypingEngine
from hotkeys import HotkeyManager
from theme import C, F

user32 = ctypes.WinDLL("user32", use_last_error=True)
user32.GetForegroundWindow.restype = ctypes.c_void_p
user32.GetWindowThreadProcessId.argtypes = (ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint))
user32.SetForegroundWindow.argtypes = (ctypes.c_void_p,)
user32.SetForegroundWindow.restype = ctypes.c_bool

APP = "Blurt"
SELF_PID = os.getpid()

IDLE_POLL_MS = 150
BUSY_POLL_MS = 40
WATCH_SECONDS = 0.3


def _foreground() -> tuple[int, int]:
    handle = user32.GetForegroundWindow()
    if not handle:
        return 0, 0
    pid = ctypes.c_uint(0)
    user32.GetWindowThreadProcessId(handle, ctypes.byref(pid))
    return int(handle), int(pid.value)


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.configure(bg=C["bg"])
        self.title(APP)
        self.geometry("780x740")
        self.minsize(680, 600)

        self._closing = False
        self._prev_hwnd = 0
        self._indeterminate = False
        self._queue: queue.Queue = queue.Queue()

        self.engine = TypingEngine(self._emit)
        self.settings = store.load()

        self._make_vars()
        theme.apply_ttk(self)
        self._build_ui()
        self._restore()

        self._dark_titlebar()
        self._start_focus_watch()

        self.hk = HotkeyManager(self._emit)
        self.hk.start({0x77: "start", 0x78: "stop"})

        self.protocol("WM_DELETE_WINDOW", self._on_close)
        self.after(80, self._poll)
        self.after(400, self._check_hotkeys)
        self._set_status("Ready. Paste text, focus your target window, press F8.", "muted")
        self.text.focus_set()

    # -- construction -----------------------------------------------------
    def _make_vars(self):
        data = self.settings
        self.var_loops = tk.StringVar(value=str(data.get("loops", 1)))
        self.var_gap = tk.StringVar(value=str(data.get("gap_ms", 0)))
        self.var_inf = tk.IntVar(value=int(bool(data.get("infinite", False))))
        self.var_enter = tk.IntVar(value=int(bool(data.get("auto_enter", False))))
        self.var_paste = tk.IntVar(value=int(bool(data.get("paste_mode", False))))

    def _build_ui(self):
        self.grid_columnconfigure(0, weight=1)
        self.grid_rowconfigure(0, weight=1)

        main = tk.Frame(self, bg=C["bg"])
        main.grid(row=0, column=0, sticky="nsew", padx=22, pady=18)
        main.grid_columnconfigure(0, weight=1)
        main.grid_rowconfigure(2, weight=1)

        header = tk.Frame(main, bg=C["bg"])
        header.grid(row=0, column=0, sticky="ew")
        header.grid_columnconfigure(0, weight=1)

        tk.Label(header, text=APP, bg=C["bg"], fg=C["text"], font=F["title"]).grid(
            row=0, column=0, sticky="w"
        )
        tk.Label(
            header, text="instant auto-typer", bg=C["bg"], fg=C["faint"], font=F["sub"]
        ).grid(row=1, column=0, sticky="w")

        self.pill = tk.Label(
            header,
            text="\u25cf Ready",
            bg=C["panel"],
            fg=C["ok"],
            font=F["chip"],
            padx=12,
            pady=5,
        )
        self.pill.grid(row=0, column=1, rowspan=2, sticky="e")

        hints = tk.Frame(main, bg=C["bg"])
        hints.grid(row=1, column=0, sticky="ew", pady=(14, 10))
        self._chip(hints, "F8  blurt", accent=True).pack(side="left")
        self._chip(hints, "F9  stop").pack(side="left", padx=(6, 0))
        tk.Label(
            hints,
            text="  works while another window is focused",
            bg=C["bg"],
            fg=C["faint"],
            font=F["sub"],
        ).pack(side="left")

        box = tk.Frame(main, bg=C["border"])
        box.grid(row=2, column=0, sticky="nsew")
        box.grid_columnconfigure(0, weight=1)
        box.grid_rowconfigure(0, weight=1)

        self.text = tk.Text(
            box,
            bg=C["panel2"],
            fg=C["text"],
            insertbackground=C["accent"],
            selectbackground="#31456e",
            selectforeground="#ffffff",
            font=F["mono"],
            relief="flat",
            bd=0,
            padx=14,
            pady=12,
            wrap="word",
            undo=True,
            maxundo=200,
            spacing1=1,
            spacing3=2,
        )
        self.text.grid(row=0, column=0, sticky="nsew", padx=1, pady=1)

        scroll = ttk.Scrollbar(
            box,
            orient="vertical",
            command=self.text.yview,
            style="Blurt.Vertical.TScrollbar",
        )
        scroll.grid(row=0, column=1, sticky="ns", pady=1, padx=(0, 1))
        self.text.configure(yscrollcommand=scroll.set)

        self.text.bind("<<Modified>>", self._on_modified)
        self.text.bind("<Control-a>", self._select_all)

        bar = tk.Frame(main, bg=C["bg"])
        bar.grid(row=3, column=0, sticky="ew", pady=(8, 12))
        bar.grid_columnconfigure(0, weight=1)

        self.count_lbl = tk.Label(bar, text="0 chars", bg=C["bg"], fg=C["faint"], font=F["sub"])
        self.count_lbl.grid(row=0, column=0, sticky="w")

        actions = tk.Frame(bar, bg=C["bg"])
        actions.grid(row=0, column=1, sticky="e")
        theme.button(actions, "Paste", self._paste_into_box, kind="subtle", padx=12, pady=4).pack(
            side="left"
        )
        theme.button(actions, "Copy", self._copy_box, kind="subtle", padx=12, pady=4).pack(
            side="left", padx=(6, 0)
        )
        theme.button(actions, "Clear", self._clear_box, kind="subtle", padx=12, pady=4).pack(
            side="left", padx=(6, 0)
        )

        opts = tk.Frame(
            main,
            bg=C["panel"],
            highlightthickness=1,
            highlightbackground=C["border"],
        )
        opts.grid(row=4, column=0, sticky="ew")
        inner = tk.Frame(opts, bg=C["panel"])
        inner.pack(fill="x", padx=14, pady=12)

        g_loops = tk.Frame(inner, bg=C["panel"])
        g_loops.pack(side="left")
        tk.Label(g_loops, text="Loops", bg=C["panel"], fg=C["faint"], font=F["sub"]).pack(
            anchor="w"
        )
        loop_row = tk.Frame(g_loops, bg=C["panel"])
        loop_row.pack(anchor="w", pady=(5, 0))
        self.spin_loops = self._spin(loop_row, self.var_loops, 1, 9999)
        self.spin_loops.pack(side="left")
        theme.check(loop_row, "\u221e", self.var_inf, bg=C["panel"]).pack(side="left", padx=(10, 0))

        g_gap = tk.Frame(inner, bg=C["panel"])
        g_gap.pack(side="left", padx=(22, 0))
        tk.Label(g_gap, text="Gap (ms)", bg=C["panel"], fg=C["faint"], font=F["sub"]).pack(
            anchor="w"
        )
        self.spin_gap = self._spin(g_gap, self.var_gap, 0, 2000)
        self.spin_gap.pack(anchor="w", pady=(5, 0))

        g_tog = tk.Frame(inner, bg=C["panel"])
        g_tog.pack(side="right")
        theme.check(g_tog, "Auto-Enter after each pass", self.var_enter, bg=C["panel"]).pack(
            anchor="w"
        )
        theme.check(g_tog, "Paste mode (Ctrl+V)", self.var_paste, bg=C["panel"]).pack(
            anchor="w", pady=(4, 0)
        )

        self.var_inf.trace_add("write", self._toggle_infinite)

        prog = tk.Frame(main, bg=C["bg"])
        prog.grid(row=5, column=0, sticky="ew", pady=(14, 8))
        prog.grid_columnconfigure(0, weight=1)
        self.pb = ttk.Progressbar(
            prog,
            style="Blurt.Horizontal.TProgressbar",
            maximum=100,
            mode="determinate",
        )
        self.pb.grid(row=0, column=0, sticky="ew")

        self.status_lbl = tk.Label(
            main,
            text="Ready.",
            bg=C["bg"],
            fg=C["muted"],
            font=F["sub"],
            anchor="w",
        )
        self.status_lbl.grid(row=6, column=0, sticky="ew", pady=(0, 10))

        buttons = tk.Frame(main, bg=C["bg"])
        buttons.grid(row=7, column=0, sticky="ew")
        buttons.grid_columnconfigure(0, weight=1)

        self.btn_start = theme.button(
            buttons,
            "Blurt      F8",
            lambda: self._begin(via_button=True),
            kind="accent",
            font=("Segoe UI", 11, "bold"),
            pady=11,
        )
        self.btn_start.grid(row=0, column=0, sticky="ew")

        self.btn_stop = theme.button(buttons, "Stop   F9", self._stop_typing, kind="ghost", pady=11)
        self.btn_stop.grid(row=0, column=1, sticky="e", padx=(10, 0))
        self.btn_stop.configure(state="disabled")

    def _spin(self, parent, variable, low, high):
        return tk.Spinbox(
            parent,
            from_=low,
            to=high,
            width=5,
            textvariable=variable,
            bg=C["panel2"],
            fg=C["text"],
            buttonbackground=C["panel2"],
            insertbackground=C["accent"],
            relief="flat",
            bd=0,
            highlightthickness=1,
            highlightbackground=C["border"],
            highlightcolor=C["accent"],
            font=F["body"],
            justify="center",
        )

    def _chip(self, parent, text, accent=False):
        return tk.Label(
            parent,
            text=text,
            bg=C["panel2"] if not accent else "#1d2942",
            fg=C["accent"] if accent else C["muted"],
            font=F["chip"],
            padx=8,
            pady=3,
        )

    def _restore(self):
        text = self.settings.get("text", "")
        if text:
            self.text.insert("1.0", text)
        self.text.edit_modified(False)
        self._update_count()
        geometry = self.settings.get("geometry")
        if isinstance(geometry, str) and "x" in geometry:
            try:
                self.geometry(geometry)
            except tk.TclError:
                pass

    def _dark_titlebar(self):
        try:
            handle = user32.GetParent(self.winfo_id()) or self.winfo_id()
            for attribute in (20, 19):
                value = ctypes.c_int(1)
                result = ctypes.windll.dwmapi.DwmSetWindowAttribute(
                    ctypes.c_void_p(handle),
                    attribute,
                    ctypes.byref(value),
                    ctypes.sizeof(value),
                )
                if result == 0:
                    break
        except Exception:
            pass

    # -- background loops -------------------------------------------------
    def _start_focus_watch(self):
        def watch():
            last = 0
            while not self._closing:
                handle, pid = _foreground()
                if handle and pid != SELF_PID and handle != last:
                    last = handle
                    self._prev_hwnd = handle
                time.sleep(WATCH_SECONDS)

        threading.Thread(target=watch, name="blurt-focus", daemon=True).start()

    def _emit(self, kind, payload):
        self._queue.put((kind, payload))

    def _poll(self):
        try:
            while True:
                kind, payload = self._queue.get_nowait()
                self._handle(kind, payload)
        except queue.Empty:
            pass

        if not self._closing:
            delay = BUSY_POLL_MS if self.engine.running else IDLE_POLL_MS
            self.after(delay, self._poll)

    def _handle(self, kind, payload):
        if kind == "hotkey":
            if payload == "start":
                self._begin(via_button=False)
            else:
                self._stop_typing()
        elif kind == "progress":
            self.pb["value"] = float(payload) * 100.0
        elif kind == "status":
            text, tone = payload
            self._set_status(text, tone)
        elif kind == "done":
            self._on_done(payload)
        elif kind == "error":
            self._set_status(payload, "error")
            self._set_pill("\u25cf Error", C["danger"])
        elif kind == "idle":
            self.pb.stop()
            self.pb.configure(mode="determinate")
            self._indeterminate = False
            self._set_running(False)

    def _check_hotkeys(self):
        missing = [name for vk, name in ((0x77, "F8"), (0x78, "F9")) if vk not in self.hk.ok]
        if missing:
            self._set_status(
                f"{', '.join(missing)} unavailable - another app may already own it.", "warn"
            )

    # -- actions ----------------------------------------------------------
    def _begin(self, via_button: bool):
        if self.engine.running:
            self._set_status("Already blurting.", "muted")
            return

        text = self.text.get("1.0", "end-1c")
        if not text.strip():
            self._set_status("Nothing to type yet - paste or write something first.", "warn")
            self.text.focus_set()
            return

        options = self._read_options()
        if options is None:
            return

        handoff = 0.0
        if via_button:
            if not self._prev_hwnd:
                self._set_status("Focus the window you want to type into, then press F8.", "warn")
                return
            user32.SetForegroundWindow(self._prev_hwnd)
            handoff = 0.12

        self.pb.stop()
        self._indeterminate = bool(options["infinite"])
        self.pb.configure(mode="indeterminate" if self._indeterminate else "determinate")
        self.pb["value"] = 0
        if self._indeterminate:
            self.pb.start(14)

        self._set_running(True)
        self._set_pill("\u25cf Typing", C["accent"])
        self._set_status("Blurting...", "busy")
        self.engine.start(text, **options, handoff=handoff)

    def _read_options(self):
        try:
            loops = max(1, int(self.var_loops.get()))
        except ValueError:
            self._set_status("Loops must be a whole number.", "warn")
            return None
        try:
            gap = max(0, int(self.var_gap.get() or 0))
        except ValueError:
            gap = 0
        return {
            "loops": loops,
            "infinite": bool(self.var_inf.get()),
            "auto_enter": bool(self.var_enter.get()),
            "paste_mode": bool(self.var_paste.get()),
            "gap_ms": gap,
        }

    def _stop_typing(self):
        if not self.engine.running:
            return
        self.engine.stop()
        self._set_status("Stopping...", "warn")

    def _on_done(self, info):
        chars = int(info.get("chars", 0))
        passes = int(info.get("passes", 1))
        ms = int(info.get("ms", 0))
        if info.get("stopped"):
            self._set_status(f"Stopped after {chars:,} characters.", "warn")
            self._set_pill("\u25cf Stopped", C["warn"])
            return

        self.pb["value"] = 100
        detail = f"{passes:,} passes" if passes > 1 else f"{chars:,} chars"
        timing = f"{ms:,} ms" if ms >= 1 else "instantly"
        self._set_status(f"Done - {detail} in {timing}.", "ok")
        self._set_pill("\u25cf Done", C["ok"])

    # -- small helpers ----------------------------------------------------
    def _set_running(self, running: bool):
        self.btn_start.configure(state="disabled" if running else "normal")
        self.btn_stop.configure(state="normal" if running else "disabled")

    def _set_status(self, text: str, tone: str = "muted"):
        colors = {
            "muted": C["muted"],
            "ok": C["ok"],
            "warn": C["warn"],
            "error": C["danger"],
            "busy": C["accent"],
        }
        self.status_lbl.configure(text=text, fg=colors.get(tone, C["muted"]))

    def _set_pill(self, text: str, color: str):
        self.pill.configure(text=text, fg=color)

    def _toggle_infinite(self, *_args):
        self.spin_loops.configure(state="disabled" if self.var_inf.get() else "normal")

    def _select_all(self, _event=None):
        self.text.tag_add("sel", "1.0", "end-1c")
        self.text.mark_set("insert", "1.0")
        return "break"

    def _on_modified(self, _event=None):
        if self.text.edit_modified():
            self.text.edit_modified(False)
            self._update_count()

    def _update_count(self):
        content = self.text.get("1.0", "end-1c")
        words = len(content.split())
        self.count_lbl.configure(text=f"{len(content):,} chars \u00b7 {words:,} words")

    def _paste_into_box(self):
        try:
            data = clipboard.get_text()
        except Exception as exc:
            self._set_status(f"Clipboard error: {exc}", "error")
            return
        if not data:
            self._set_status("Clipboard is empty.", "warn")
            return
        self.text.delete("1.0", "end")
        self.text.insert("1.0", data)
        self.text.focus_set()
        self._set_status(f"Pasted {len(data):,} chars.", "muted")

    def _copy_box(self):
        content = self.text.get("1.0", "end-1c")
        if not content:
            return
        try:
            clipboard.set_text(content)
            self._set_status("Copied to clipboard.", "muted")
        except Exception as exc:
            self._set_status(f"Clipboard error: {exc}", "error")

    def _clear_box(self):
        self.text.delete("1.0", "end")
        self.text.focus_set()
        self._set_status("Cleared.", "muted")

    # -- shutdown ---------------------------------------------------------
    def _on_close(self):
        if self._closing:
            return
        self._closing = True
        self.engine.stop()
        try:
            self.hk.stop()
        except Exception:
            pass
        store.save(
            {
                "text": self.text.get("1.0", "end-1c"),
                "loops": self.var_loops.get(),
                "gap_ms": self.var_gap.get(),
                "infinite": bool(self.var_inf.get()),
                "auto_enter": bool(self.var_enter.get()),
                "paste_mode": bool(self.var_paste.get()),
                "geometry": self.geometry(),
            }
        )
        self.destroy()


def main():
    if os.name != "nt":
        raise SystemExit("Blurt runs on Windows only.")
    try:
        ctypes.windll.shcore.SetProcessDpiAwareness(1)
    except Exception:
        pass
    App().mainloop()


if __name__ == "__main__":
    main()
