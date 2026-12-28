#!/usr/bin/env python3
"""isolate.py <out-dir> <test>...: for each expected `rejected` line of a test, a copy with every other top-level function or
namespace blanked (line numbers kept), run through base and tip (verify with the silicon_timeout hook). Also `--drop <regex>`
blanks matching lines in the whole file instead.  Prints one line per (test, line): base result, tip result."""
import os
import re
import subprocess
import sys
from pathlib import Path

S = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1")


def chunks(lines):
    """(first, last, text) of the top-level pieces of the file (0-based line indices, inclusive)."""
    out, depth, start = [], 0, 0
    for i, line in enumerate(lines):
        code = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|//.*', "", line)
        for ch in code:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
        s = code.strip()
        if depth == 0 and (s.endswith("}") or s.endswith(";") or s.startswith("#") or s == ""):
            out.append((start, i, "\n".join(lines[start:i + 1])))
            start = i + 1
    if start < len(lines):
        out.append((start, len(lines) - 1, "\n".join(lines[start:])))
    return out


def is_unit(text):
    body = "\n".join(x for x in text.split("\n") if not x.strip().startswith(("//", "#")))
    return bool(re.search(r"(?m)^\s*namespace\b[^\n;]*\n?\s*\{", body)) or bool(re.search(r"\)[^;={]*\{", body))


def run(w, src):
    p = subprocess.run([f"{S}/step0/bin/{w}/cerastes", "verify", str(src), "--std=c++20",
                        "--cerastes_verify_selftest=silicon_timeout"], cwd=S / f"{w}-wt", capture_output=True, text=True,
                       timeout=600)
    text = p.stdout + p.stderr
    if "Silicon did not finish" in text:
        return "ACCEPTED"
    ds = re.findall(r'^"[^"]+", line (\d+)(?: \(col\. \d+\))?: error #([A-Za-z0-9_-]+)', text, re.M)
    return f"exit {p.returncode}: " + ", ".join(f"{t.replace('cerastes-', '')}@L{n}" for n, t in ds)


def main(argv):
    out = Path(argv[0])
    out.mkdir(parents=True, exist_ok=True)
    for test in argv[1:]:
        path = S / "base-wt" / test
        lines = path.read_text().split("\n")
        expects = [int(m.group(1)) for m in (re.match(r"// expect: rejected \S+ @ L(\d+)", x) for x in lines) if m]
        cs = chunks(lines)
        for ln in expects:
            keep = list(lines)
            for a, b, text in cs:
                if not (a <= ln - 1 <= b) and is_unit(text):
                    for k in range(a, b + 1):
                        if not lines[k].strip().startswith(("#", "//")):
                            keep[k] = ""
            f = out / f"{Path(test).stem}__L{ln}.cpp"
            f.write_text("\n".join(keep))
            print(Path(test).stem, f"L{ln}", "| base:", run("base", f), "| tip:", run("tip", f), flush=True)


if __name__ == "__main__":
    main(sys.argv[1:])
