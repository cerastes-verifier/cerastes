#!/usr/bin/env python3
"""Cost of a narrow rule: the tests, doc examples and self-test programs of base-wt in which a `##` of the program's own can
meet the expansion of a macro that is defined outside the program.
 (1) files whose own text (with the program headers they include by quotes) defines a macro with `##` ("pasting");
 (2) a macro of the program that names a pasting macro (transitively) "forwards" to it;
 (3) of those, the uses whose arguments (in code or in another macro's body) name a macro of the translation unit that the
     program's own text does not define ("external": system, library, cerastes.h, predefined).
Self-test programs (string literals of selftest.cpp and scripts/test_*.py) are reported separately, unit = the source file."""
import concurrent.futures, re, sys
from pathlib import Path
from common import *
from scan import LIT, blank, embedded

IDENT = re.compile(r"[A-Za-z_$][A-Za-z0-9_$]*")
DEFINE = re.compile(r"^\s*(?:#|%:)\s*define\s+([A-Za-z_$][A-Za-z0-9_$]*)(\(([^)]*)\))?(.*)$")


HIDDEN = {"__LINE__", "__FILE__", "__COUNTER__", "__DATE__", "__TIME__", "__FILE_NAME__", "__BASE_FILE__", "__TIMESTAMP__",
          "__INCLUDE_LEVEL__"}


def logical(code):
    """(line number, logical line) after joining backslash continuations"""
    lines = code.split("\n")
    i = 0
    while i < len(lines):
        s, n = lines[i], i + 1
        while s.endswith("\\") and i + 1 < len(lines):
            i += 1
            s = s[:-1] + " " + lines[i]
        yield n, s
        i += 1


def program_text(p, seen):
    """[(file, line, logical line)] of the file and the headers it includes by quotes, comments and literals blanked"""
    if p in seen or not p.is_file() or not p.resolve().is_relative_to(B):
        return []
    seen.add(p)
    raw = p.read_text(errors="replace")
    out = []
    for inc in re.findall(r'(?m)^\s*#\s*include\s+"([^"]+)"', raw):
        for base in (p.parent, p.parent / "headers", p.parent.parent / "headers"):
            if (base / inc).is_file():
                out += program_text(base / inc, seen)
                break
    code = LIT.sub(lambda m: blank(m, False), raw)
    out += [(str(p.relative_to(B)), n, s) for n, s in logical(code)]
    return out


def calls(line, name):
    """the argument texts of each invocation of `name` in the line"""
    for m in re.finditer(r"(?<![A-Za-z0-9_$])%s(?![A-Za-z0-9_$])\s*\(" % re.escape(name), line):
        d, i = 1, m.end()
        while i < len(line) and d:
            d += line[i] == "("
            d -= line[i] == ")"
            i += 1
        yield line[m.end():i - 1]


def analyse(text):
    macros = {}
    for f, n, s in text:
        m = DEFINE.match(s)
        if m:
            macros.setdefault(m.group(1), []).append((f, n, m.group(3), m.group(4)))
    pasting = {k for k, v in macros.items() if any("##" in b or "%:%:" in b for *_, b in v)}
    reach = set(pasting)
    while True:
        more = {k for k, v in macros.items() if k not in reach
                and any(set(IDENT.findall(b)) & reach for *_, b in v)}
        if not more:
            break
        reach |= more
    uses = []
    for f, n, s in text:
        m = DEFINE.match(s)
        body = m.group(4) if m else s
        own_params = set(IDENT.findall(m.group(3) or "")) if m else set()
        if m is None and re.match(r"\s*#", s):
            body = s
        for k in reach:
            for args in calls(body, k):
                ids = [x for x in IDENT.findall(args) if x not in own_params]
                uses.append((f, n, k, ids))
        # an object-like pasting macro, or one named without arguments
        if m and m.group(1) in pasting and m.group(3) is None:
            uses.append((f, n, m.group(1), IDENT.findall(body)))
    return macros, pasting, reach, uses


def tu_macros(p):
    lang = "c" if p.suffix == ".c" else "cpp"
    rs = readers()
    out = set()
    for spec in ([rs["fe.c"]] if lang == "c" else [rs["fe.s16"], rs["fe.libcxx"]]):
        r = run([*spec[2], "--list_macros", str(p)])
        if r.returncode == 0:
            out |= set(re.findall(r"(?m)^#define ([A-Za-z_$][A-Za-z0-9_$]*)", r.stdout))
    return out


def main():
    files = []
    for root in ("tests", "doc/modules/ROOT/examples"):
        files += sorted(p for p in (B / root).rglob("*") if p.suffix in (".c", ".cpp"))
    shaped = []
    for p in files:
        text = program_text(p, set())
        if not any("##" in s or "%:%:" in s for _, _, s in text):
            continue
        macros, pasting, reach, uses = analyse(text)
        if pasting:
            shaped.append((p, macros, pasting, reach, uses))
    print("files examined", len(files), "; with a pasting macro of their own", len(shaped))
    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
        tus = list(pool.map(lambda x: tu_macros(x[0]), shaped))
    meet = []
    for (p, macros, pasting, reach, uses), tu in zip(shaped, tus):
        external = (tu | HIDDEN) - set(macros)

        def through(x, seen):
            """x, and what the bodies of the program's own macros of that name lead to"""
            yield x
            if x in macros and x not in seen:
                seen.add(x)
                for f, n, params, body in macros[x]:
                    for y in IDENT.findall(body):
                        if y not in set(IDENT.findall(params or "")):
                            yield from through(y, seen)

        hits = sorted({(f, n, k, y) for f, n, k, ids in uses for x in ids for y in through(x, set()) if y in external})
        expect = "; ".join(re.findall(r"(?m)^// (expect: .*)$", p.read_text(errors="replace")))
        rel = str(p.relative_to(B))
        print(f"SHAPE\t{rel}\t{expect}\tpasting={','.join(sorted(pasting))}\tmeets={len(hits)}")
        if hits:
            meet.append((rel, expect, hits))
    print("files where an argument names an external macro:", len(meet))
    for rel, expect, hits in meet:
        print(f"MEET\t{rel}\t{expect}\t" + " ".join(f"{f}:{n}:{k}({x})" for f, n, k, x in hits[:8]))
    for p in [B / "src/driver/selftest.cpp", *sorted((B / "scripts").glob("test_*.py"))]:
        code = embedded(p.read_text(errors="replace"))
        ds = [(n, m.group(1)) for n, s in logical(code) for m in [DEFINE.match(s.strip())] if m and "##" in s]
        if ds:
            print(f"SELFTEST\t{p.relative_to(B)}\t{len(ds)} pasting defines at lines {[n for n, _ in ds][:12]}")


main()
