#!/usr/bin/env python3
"""
Utilities / output — Pretty-print JSON from a file or stdin.
"""
from __future__ import annotations

import argparse
import json
import sys


def main() -> None:
    parser = argparse.ArgumentParser(description="Pretty-print JSON")
    parser.add_argument(
        "file",
        nargs="?",
        help="JSON file (default: read stdin)",
    )
    parser.add_argument(
        "-i",
        "--indent",
        type=int,
        default=2,
        help="Indentation spaces (default: 2)",
    )
    args = parser.parse_args()

    if args.file:
        with open(args.file, encoding="utf-8") as f:
            data = json.load(f)
    else:
        data = json.load(sys.stdin)

    print(json.dumps(data, indent=args.indent, ensure_ascii=False, sort_keys=False))


if __name__ == "__main__":
    main()
