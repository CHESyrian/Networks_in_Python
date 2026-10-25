#!/usr/bin/env python3
"""
Simple multi-level AMAT calculator.

Examples:
    python3 amat.py --l1-hit 1 --l1-miss 0.05 --mem 100
    python3 amat.py --l1-hit 1 --l1-miss 0.05 --l2-hit 12 --l2-miss 0.2 --mem 120
"""

import argparse


def amat_two_level(l1_hit: float, l1_miss: float, mem: float) -> float:
    return l1_hit + l1_miss * mem


def amat_three_level(l1_hit: float, l1_miss: float,
                     l2_hit: float, l2_miss: float, mem: float) -> float:
    return l1_hit + l1_miss * (l2_hit + l2_miss * mem)


def main() -> None:
    p = argparse.ArgumentParser(description="AMAT calculator")
    p.add_argument("--l1-hit", type=float, required=True,
                   help="L1 hit time (cycles)")
    p.add_argument("--l1-miss", type=float, required=True,
                   help="L1 miss rate (fraction, e.g. 0.05)")
    p.add_argument("--l2-hit", type=float, default=None,
                   help="L2 hit time (cycles); omit for single-level")
    p.add_argument("--l2-miss", type=float, default=None,
                   help="L2 local miss rate (fraction)")
    p.add_argument("--mem", type=float, required=True,
                   help="Main-memory access time / miss penalty (cycles)")
    args = p.parse_args()

    if args.l2_hit is None:
        result = amat_two_level(args.l1_hit, args.l1_miss, args.mem)
        print("Single-level (L1 → Memory)")
        print(f"  AMAT = {args.l1_hit} + {args.l1_miss} × {args.mem}")
    else:
        if args.l2_miss is None:
            p.error("--l2-miss is required when --l2-hit is given")
        result = amat_three_level(args.l1_hit, args.l1_miss,
                                  args.l2_hit, args.l2_miss, args.mem)
        print("Two-level (L1 → L2 → Memory)")
        print(f"  AMAT = {args.l1_hit} + {args.l1_miss} × "
              f"({args.l2_hit} + {args.l2_miss} × {args.mem})")

    print(f"  AMAT = {result:.4f} cycles")


if __name__ == "__main__":
    main()
