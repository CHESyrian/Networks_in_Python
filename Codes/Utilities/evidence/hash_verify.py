#!/usr/bin/env python3
"""
Utilities / evidence — SHA-256 hashes of one or more files.
Useful for integrity checks during lab IR exercises.
"""
from __future__ import annotations

import argparse
import hashlib
import sys
from pathlib import Path


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Compute SHA-256 for lab evidence files."
    )
    parser.add_argument(
        "files",
        nargs="+",
        type=Path,
        help="One or more file paths",
    )
    args = parser.parse_args()

    exit_code = 0
    for p in args.files:
        if not p.is_file():
            print(f"[!] Not a file or missing: {p}", file=sys.stderr)
            exit_code = 1
            continue
        digest = sha256_file(p)
        print(f"{digest}  {p}")
    sys.exit(exit_code)


if __name__ == "__main__":
    main()
