import os

os.system("")  # enables ANSI colours on Windows
C, G, Y, R, X = "\033[96m", "\033[92m", "\033[93m", "\033[91m", "\033[0m"

def convert(s, to_gray):
    out = [s[0]]
    for i in range(1, len(s)):
        prev = s[i-1] if to_gray else out[i-1]
        out.append("0" if prev == s[i] else "1")
    return "".join(out)

def main():
    while True:
        print(f"\n{C}╔══════════════════════════╗\n║   XOR TRUTH CONVERTER    ║\n╚══════════════════════════╝{X}")
        print(" 1) Binary → Gray\n 2) Gray → Binary\n 3) XOR truth table\n 0) Exit")
        choice = input(f"{Y}Choose: {X}").strip()
        if choice == "0":
            break
        if choice == "3":
            print(" A B | A^B\n 0 0 |  0\n 0 1 |  1\n 1 0 |  1\n 1 1 |  0")
            continue
        if choice not in ("1", "2"):
            print(f"{R}Invalid choice{X}")
            continue
        s = input("Enter bits: ").strip()
        if not s or set(s) - {"0", "1"}:
            print(f"{R}Use only 0 and 1{X}")
            continue
        out = convert(s, choice == "1")
        if len(s) <= 16:
            for i in range(1, len(s)):
                prev = s[i-1] if choice == "1" else out[i-1]
                print(f"  bit {i+1}: {prev} XOR {s[i]} = {out[i]}")
        print(f"{G}Result ({len(out)} bits): {out}{X}")

if __name__ == "__main__":
    try:
        main()
    except (EOFError, KeyboardInterrupt):
        print()
