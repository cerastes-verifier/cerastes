#!/usr/bin/env python3
"""witness_need.py <dir|file>...   (lint-owner scratch; reads texts only, never imports the lint)
Upper-bound classifier: which Viper texts hold a row group rooted at a formal, a result or a global that a structure type's table must explain.
A text is a CANDIDATE when it declares a structure allocation (`method alloc_struct_<n>_<tag>`) and
  G  a line names a global `GB_x()` together with `member(`   (a structure global, or an array of structures: program_start's groups and any row over it)
  F  a non-allocation method has a `Ref` formal X and some line of the method has `member(` whose first argument chain starts at X
  R  a non-allocation method has a `Ref` result X and some line of the method has `member(` whose first argument chain starts at X
(rows over a local are not candidates).  Prints per-text kinds and totals."""
import re, sys
from pathlib import Path
ALLOC = re.compile(r"^method alloc_(struct_[0-9]+_\w+)\(", re.M)
METH = re.compile(r"^method (\S+?)\((.*?)\)(?: returns \((.*?)\))?", re.M)
def refs(arglist):
    return [m.group(1) for m in re.finditer(r"([\w$']+): Ref", arglist or "")]
def kinds(text):
    if not ALLOC.search(text):
        return set(), 0
    types = set(ALLOC.findall(text))
    out = set()
    lines = text.split("\n")
    code = [l.split("//")[0] for l in lines]
    if any(re.search(r"GB_[\w$']+\(\)", l) and "member(" in l for l in code):
        out.add("G")
    heads = [(i, m) for i, l in enumerate(lines) for m in [METH.match(l)] if m]
    for k, (i, m) in enumerate(heads):
        name = m.group(1)
        if name.startswith("alloc_") or name == "program_start":
            continue
        end = heads[k + 1][0] if k + 1 < len(heads) else len(lines)
        body = "\n".join(code[i + 1:end])
        for kind, group in (("F", m.group(2)), ("R", m.group(3))):
            for x in refs(group):
                if re.search(r"member\((?:loc\(block_of\()*" + re.escape(x) + r"\b", body) or re.search(r"loc\(member\(" + re.escape(x) + r"\b", body):
                    out.add(kind)
    return out, len(types)
def main():
    files = []
    for p in sys.argv[1:]:
        pp = Path(p)
        files += [str(pp)] if pp.is_file() else sorted(str(x) for x in pp.rglob("*.vpr") if not x.name.startswith("._"))
    tot = {"files": 0, "candidates": 0, "two_types": 0, "G": 0, "F": 0, "R": 0}
    for f in files:
        k, nt = kinds(Path(f).read_text(errors="replace"))
        tot["files"] += 1
        if k:
            tot["candidates"] += 1
            tot["two_types"] += nt >= 2
            for x in k: tot[x] += 1
            if "-v" in sys.argv[0:1] or True:
                print(f"{f}\t{''.join(sorted(k))}\ttypes={nt}")
    print("TOTAL", tot)
main()
