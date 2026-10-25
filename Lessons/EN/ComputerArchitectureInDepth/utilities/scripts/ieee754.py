#!/usr/bin/env python3
"""
Minimal IEEE 754 binary32 / binary64 inspector.

Usage:
    python3 ieee754.py 0.1
    python3 ieee754.py 1.0 --bits 32
    python3 ieee754.py 0x3F800000 --hex --bits 32
"""

import argparse
import struct
import sys


def float_to_bits(value: float, bits: int) -> int:
    if bits == 32:
        return struct.unpack(">I", struct.pack(">f", value))[0]
    if bits == 64:
        return struct.unpack(">Q", struct.pack(">d", value))[0]
    raise ValueError("bits must be 32 or 64")


def bits_to_float(raw: int, bits: int) -> float:
    if bits == 32:
        return struct.unpack(">f", struct.pack(">I", raw & 0xFFFFFFFF))[0]
    if bits == 64:
        return struct.unpack(">d", struct.pack(">Q", raw & 0xFFFFFFFFFFFFFFFF))[0]
    raise ValueError("bits must be 32 or 64")


def describe(raw: int, bits: int) -> None:
    if bits == 32:
        sign_b, exp_b, frac_b = 1, 8, 23
        bias = 127
    else:
        sign_b, exp_b, frac_b = 1, 11, 52
        bias = 1023

    sign = (raw >> (bits - 1)) & 1
    exp_field = (raw >> frac_b) & ((1 << exp_b) - 1)
    frac = raw & ((1 << frac_b) - 1)

    print(f"Raw bits ({bits}): 0x{raw:0{bits // 4}X}")
    print(f"Binary     : {raw:0{bits}b}")
    print(f"Sign       : {sign}  ({'+' if sign == 0 else '-'})")
    print(f"Exponent   : {exp_field}  (bias {bias})")
    print(f"Fraction   : 0x{frac:X}  ({frac_b} bits)")

    if exp_field == 0:
        if frac == 0:
            print(f"Value      : {'+0.0' if sign == 0 else '-0.0'}  (zero)")
        else:
            print("Value      : subnormal")
            print(f"Exact      : {bits_to_float(raw, bits)!r}")
    elif exp_field == (1 << exp_b) - 1:
        if frac == 0:
            print(f"Value      : {'+' if sign == 0 else '-'}Infinity")
        else:
            print("Value      : NaN")
    else:
        true_exp = exp_field - bias
        print(f"True exp   : {true_exp}")
        print(f"Exact      : {bits_to_float(raw, bits)!r}")


def main() -> None:
    parser = argparse.ArgumentParser(description="IEEE 754 inspector")
    parser.add_argument("value", help="floating-point number or hex bit pattern")
    parser.add_argument("--bits", type=int, choices=[32, 64], default=64)
    parser.add_argument("--hex", action="store_true",
                        help="interpret value as hexadecimal bit pattern")
    args = parser.parse_args()

    if args.hex:
        raw = int(args.value, 16)
        describe(raw, args.bits)
    else:
        val = float(args.value)
        raw = float_to_bits(val, args.bits)
        describe(raw, args.bits)


if __name__ == "__main__":
    main()
