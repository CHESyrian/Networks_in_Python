#!/usr/bin/env python3
"""
Utilities / lab — Guard that refuses non-lab targets.

Default allowed ranges are common VirtualBox/VMware host-only and
private lab networks. Override with --allow or environment variable
LAB_ALLOWED_CIDRS (comma-separated).

Exit codes:
  0  target is inside an allowed range
  1  target is outside allowed ranges (or invalid)
"""
from __future__ import annotations

import argparse
import ipaddress
import os
import sys

DEFAULT_CIDRS = [
    "192.168.56.0/24",   # VirtualBox host-only default
    "192.168.57.0/24",
    "10.0.0.0/8",        # common private lab
    "172.16.0.0/12",
    "192.168.0.0/16",
]


def parse_cidrs(raw: str | None) -> list[ipaddress.IPv4Network]:
    if not raw:
        return [ipaddress.ip_network(c) for c in DEFAULT_CIDRS]
    nets = []
    for part in raw.split(","):
        part = part.strip()
        if part:
            nets.append(ipaddress.ip_network(part, strict=False))
    return nets


def is_allowed(ip: str, networks: list[ipaddress.IPv4Network]) -> bool:
    try:
        addr = ipaddress.ip_address(ip)
    except ValueError:
        return False
    return any(addr in net for net in networks)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Exit 0 only if the target IP is inside allowed lab CIDRs."
    )
    parser.add_argument("ip", help="Target IP to check")
    parser.add_argument(
        "--allow",
        default=os.environ.get("LAB_ALLOWED_CIDRS"),
        help="Comma-separated allowed CIDRs (default: common lab ranges)",
    )
    parser.add_argument(
        "-q",
        "--quiet",
        action="store_true",
        help="Print nothing on success",
    )
    args = parser.parse_args()

    networks = parse_cidrs(args.allow)
    if is_allowed(args.ip, networks):
        if not args.quiet:
            print(f"[OK] {args.ip} is inside an allowed lab range")
        sys.exit(0)

    print(f"[BLOCKED] {args.ip} is outside allowed lab ranges:", file=sys.stderr)
    for n in networks:
        print(f"  - {n}", file=sys.stderr)
    print(
        "Override with --allow or LAB_ALLOWED_CIDRS only when you intentionally "
        "expand the lab boundary.",
        file=sys.stderr,
    )
    sys.exit(1)


if __name__ == "__main__":
    main()
