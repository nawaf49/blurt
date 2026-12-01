"""Small JSON settings store in %APPDATA%\\Blurt."""

from __future__ import annotations

import json
import os
import tempfile


def _folder() -> str:
    base = os.environ.get("APPDATA") or os.path.expanduser("~")
    path = os.path.join(base, "Blurt")
    os.makedirs(path, exist_ok=True)
    return path


def path() -> str:
    return os.path.join(_folder(), "settings.json")


def load() -> dict:
    try:
        with open(path(), "r", encoding="utf-8") as handle:
            data = json.load(handle)
        return data if isinstance(data, dict) else {}
    except (OSError, ValueError):
        return {}


def save(data: dict) -> None:
    target = path()
    folder = os.path.dirname(target)
    try:
        fd, temp = tempfile.mkstemp(dir=folder, suffix=".tmp")
        with os.fdopen(fd, "w", encoding="utf-8") as handle:
            json.dump(data, handle, ensure_ascii=False, indent=2)
        os.replace(temp, target)
    except OSError:
        pass
