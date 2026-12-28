#!/usr/bin/env python3
"""Cost of refusing the names: which tests, doc examples and self-test programs of base-wt hold one in their own text.
usage: scan.py <names.tsv: name<TAB>class> [<reach.tsv: macro<TAB>names it reaches>]  -> hits on stdout as
file<TAB>line<TAB>name<TAB>route(direct|via)<TAB>context(directive|code|define|string)<TAB>expect lines
C/C++ files: comments and literals are blanked first.  selftest.cpp and scripts/test_*.py: the program text stands in
string literals, so their literals are kept and their comments blanked."""
import re, sys
from pathlib import Path
from common import B

IDENT = re.compile(r"(?<![0-9A-Za-z_$'.])[A-Za-z_$][A-Za-z0-9_$]*")
LIT = re.compile(r'//[^\n]*|/\*.*?\*/|R"([^()\\ ]*)\(.*?\)\1"|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|(?<=[0-9A-Fa-f])\'(?=[0-9A-Fa-f])',
                 re.S)


def blank(m, keep_strings):
    s = m.group(0)
    if keep_strings and not s.startswith("/"):
        return s
    return re.sub(r"[^\n]", " ", s)


def expects(text):
    return "; ".join(re.findall(r"^// (expect: .*|verify-options: .*|platform: .*)$", text, re.M))


def context(line):
    m = re.match(r"\s*#\s*([a-z_]+)", line)
    if not m:
        return "code"
    return "define" if m.group(1) in ("define", "undef") else "include" if m.group(1) == "include" else "directive"


def files():
    for root in ("tests", "doc/modules/ROOT/examples"):
        for p in sorted((B / root).rglob("*")):
            if p.suffix in (".c", ".cpp", ".h", ".hpp"):
                yield p, False
    yield B / "src/driver/selftest.cpp", True
    for p in sorted((B / "scripts").glob("test_*.py")):
        yield p, True


STRLIT = re.compile("\x27\x27\x27(.*?)\x27\x27\x27|\"\"\"(.*?)\"\"\"|R\"([^()\\\\ ]*)\\((.*?)\\)\\3\"|\"((?:\\\\.|[^\"\\\\\\n])*)\"|\x27((?:\\\\.|[^\x27\\\\\\n])*)\x27", re.S)


def embedded(text):
    """the string literals of a self-test that look like a C or C++ program, at their lines"""
    out = [""] * (text.count("\n") + 1)
    for m in STRLIT.finditer(text):
        s = next((g for i, g in enumerate(m.groups()) if g is not None and i != 2), "")
        first = text.count("\n", 0, m.start())
        for k, line in enumerate(s.replace("\\n", "\n").split("\n")):
            if re.search(r"#\s*(include|if|ifdef|ifndef|define|elif)\b|[;{}]", line) or line.strip().startswith("//"):
                i = min(first + k, len(out) - 1)
                out[i] += " " + LIT.sub(lambda x: blank(x, False), line)
    return "\n".join(out)


def main():
    names = dict(line.rstrip("\n").split("\t")[:2] for line in open(sys.argv[1]) if line.strip())
    reach = {}
    if len(sys.argv) > 2:
        for line in open(sys.argv[2]):
            m, ns = line.rstrip("\n").split("\t")[:2]
            reach[m] = ns.split(",")
    for p, strings in files():
        text = p.read_text(errors="replace")
        code = embedded(text) if strings else LIT.sub(lambda m: blank(m, False), text)
        rel = p.relative_to(B)
        exp = expects(text) if not strings else "self-test"
        for i, line in enumerate(code.split("\n"), 1):
            ctx = context(line)
            if ctx == "include":
                continue
            for n in sorted(set(IDENT.findall(line))):
                if n in names:
                    print(f"{rel}\t{i}\t{n}\tdirect\t{ctx}\t{exp}")
                elif n in reach:
                    print(f"{rel}\t{i}\t{n}>{','.join(reach[n][:4])}\tvia\t{ctx}\t{exp}")


if __name__ == "__main__":
    main()
