"""Blurt's dark theme: colours, fonts and widget helpers."""

from __future__ import annotations

import tkinter as tk
from tkinter import ttk

C = {
    "bg": "#0d0f14",
    "panel": "#141821",
    "panel2": "#1b202b",
    "border": "#252b38",
    "text": "#e9edf5",
    "muted": "#8c95a8",
    "faint": "#5f6779",
    "accent": "#5b8cff",
    "accent_hover": "#7ba3ff",
    "danger": "#ff6b78",
    "danger_bg": "#2b1a20",
    "danger_hover": "#3a2229",
    "ok": "#3ddc97",
    "warn": "#ffc06a",
}

F = {
    "title": ("Segoe UI", 22, "bold"),
    "sub": ("Segoe UI", 9),
    "body": ("Segoe UI", 10),
    "body_bold": ("Segoe UI", 10, "bold"),
    "mono": ("Consolas", 11),
    "chip": ("Segoe UI", 8, "bold"),
    "button": ("Segoe UI", 10, "bold"),
}


def apply_ttk(root: tk.Misc) -> None:
    style = ttk.Style(root)
    try:
        style.theme_use("clam")
    except tk.TclError:
        pass

    style.configure(
        "Blurt.Horizontal.TProgressbar",
        troughcolor=C["panel2"],
        background=C["accent"],
        bordercolor=C["panel2"],
        lightcolor=C["accent"],
        darkcolor=C["accent"],
        thickness=7,
    )
    style.configure(
        "Blurt.Vertical.TScrollbar",
        background=C["panel2"],
        troughcolor=C["panel"],
        bordercolor=C["panel"],
        arrowcolor=C["faint"],
        relief="flat",
    )
    style.map(
        "Blurt.Vertical.TScrollbar",
        background=[("active", C["border"])],
    )


def button(
    parent: tk.Misc,
    text: str,
    command,
    kind: str = "ghost",
    font=None,
    padx: int = 16,
    pady: int = 9,
    **kw,
) -> tk.Button:
    palette = {
        "accent": (C["accent"], "#08101f", C["accent_hover"], "#08101f"),
        "ghost": (C["panel2"], C["text"], C["border"], C["text"]),
        "subtle": (C["panel"], C["muted"], C["panel2"], C["text"]),
        "danger": (C["danger_bg"], C["danger"], C["danger_hover"], C["danger"]),
    }
    bg, fg, hover_bg, hover_fg = palette.get(kind, palette["ghost"])

    btn = tk.Button(
        parent,
        text=text,
        command=command,
        bg=bg,
        fg=fg,
        activebackground=hover_bg,
        activeforeground=hover_fg,
        disabledforeground=C["faint"],
        font=font or F["button"],
        relief="flat",
        bd=0,
        highlightthickness=0,
        cursor="hand2",
        padx=padx,
        pady=pady,
        **kw,
    )

    def on_enter(_event):
        if str(btn["state"]) != "disabled":
            btn.configure(bg=hover_bg)

    def on_leave(_event):
        btn.configure(bg=bg)

    btn.bind("<Enter>", on_enter)
    btn.bind("<Leave>", on_leave)
    return btn


def check(parent: tk.Misc, text: str, variable, bg: str | None = None) -> tk.Checkbutton:
    bg = bg or C["panel"]
    return tk.Checkbutton(
        parent,
        text=text,
        variable=variable,
        bg=bg,
        fg=C["muted"],
        activebackground=bg,
        activeforeground=C["text"],
        selectcolor=C["panel2"],
        font=F["sub"],
        bd=0,
        highlightthickness=0,
        cursor="hand2",
        anchor="w",
    )
