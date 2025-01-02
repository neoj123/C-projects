#!/usr/bin/env python3

import argparse
import subprocess
import sys

def eprint(*args, **kwargs):
    print(*args, file=sys.stderr, **kwargs)

def display_str(s):
    s = s.replace("\n", "\\n").replace("\t", "\\t")
    return f'"{s}"'

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("exe")
    args = parser.parse_args()

    expected = "Hello world!\n"

    p = subprocess.run([args.exe], capture_output=True, text=True)
    if p.stdout == expected:
        return 0

    eprint(f"Your output was {display_str(p.stdout)}, we expect it to match {display_str(expected)}")

    if len(p.stdout) != len(expected):
        eprint(f"Your output was {len(p.stdout)} bytes, we expect {len(expected)} bytes")
    if p.stdout.startswith(" "):
        eprint(f"Your output should not start with a space")
    if not p.stdout.endswith("\n"):
        eprint(f"Your output needs to end with a newline character (\\n)")
    return 1

if __name__ == "__main__":
    sys.exit(main())
