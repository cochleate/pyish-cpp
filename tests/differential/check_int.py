"""Compare pyish::Int arithmetic with Python's int. Usage: check_int.py <int_harness>"""
import random
import subprocess
import sys

EDGES = [0, 1, -1, 7, -7, 2**31, 2**32 - 1, 2**32, -(2**32), 2**62 - 1, 2**62, -(2**62), -(2**62) - 1,
         2**63 - 1, 2**63, -(2**63), 2**64 - 1, 2**64, 2**64 + 1, -(2**64) - 1, 2**128 + 1, -(2**128) - 1,
         10**30, -(10**30) + 7, 2**96 - 2**64, 3 * 2**95]


def main():
    rng = random.Random(20261203)
    values = EDGES + [rng.choice([-1, 1]) * rng.getrandbits(rng.randint(1, 300)) for _ in range(60)]
    pairs = [(a, b) for a in values for b in values]
    stdin = "".join(f"{a} {b}\n" for a, b in pairs)
    out = subprocess.run([sys.argv[1]], input=stdin, capture_output=True, text=True, check=True).stdout.splitlines()
    if len(out) != len(pairs):
        print(f"harness printed {len(out)} lines for {len(pairs)} pairs")
        return 1

    names = ["+", "-", "*", "//", "%", "<", "==", "hash"]
    failures = 0
    for (a, b), line in zip(pairs, out):
        want = [a + b, a - b, a * b] + ([a // b, a % b] if b else ["-", "-"]) + [int(a < b), int(a == b), 1]
        for name, got, expected in zip(names, line.split(), want):
            if got != str(expected):
                failures += 1
                if failures <= 20:
                    print(f"{a} {name} {b}: got {got}, Python gives {expected}")
    print(f"{len(pairs)} pairs x {len(names)} checks, {failures} mismatches")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
