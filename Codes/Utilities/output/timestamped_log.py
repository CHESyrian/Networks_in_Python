#!/usr/bin/env python3
"""
Utilities / output — Append a message with UTC timestamp to a log file.
Useful for lab notebooks and simple evidence trails.
"""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
from pathlib import Path


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Append a timestamped line to a lab log file."
    )
    parser.add_argument("message", help="Text to record")
    parser.add_argument(
        "-f",
        "--file",
        default="lab_notes.log",
        help="Log file path (default: lab_notes.log)",
    )
    args = parser.parse_args()

    path = Path(args.file)
    now = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    line = f"[{now}] {args.message}\n"
    with path.open("a", encoding="utf-8") as f:
        f.write(line)
    print(f"Appended to {path}: {line.strip()}")


if __name__ == "__main__":
    main()
