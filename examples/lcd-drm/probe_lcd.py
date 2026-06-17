#!/usr/bin/env python3
from pathlib import Path


def read_text(path: Path) -> str:
    try:
        return path.read_text(encoding="utf-8", errors="replace").strip()
    except OSError as exc:
        return f"<error: {exc}>"


def main() -> int:
    drm_root = Path("/sys/class/drm")
    if not drm_root.exists():
        print("/sys/class/drm not found")
        return 1

    found = False
    for status_path in sorted(drm_root.glob("card*-*/status")):
        connector = status_path.parent.name
        status = read_text(status_path)
        modes_path = status_path.parent / "modes"
        enabled_path = status_path.parent / "enabled"
        print(f"== {connector} ==")
        print(f"status: {status}")
        if enabled_path.exists():
            print(f"enabled: {read_text(enabled_path)}")
        if modes_path.exists():
            modes = read_text(modes_path)
            print("modes:")
            print(modes or "<none>")
        if status == "connected":
            found = True
        print()

    if not found:
        print("No connected DRM connector found.")
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

