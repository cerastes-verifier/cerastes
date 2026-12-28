#!/usr/bin/env python3
"""Public macro names after each standard header, over one library: the front end, clang and g++.

Public: not beginning with "_", plus __cpp_lib_*.  cerastes's and vlibc's own names (CERASTES_*, cerastes_*,
VLIBC_*) are counted apart.  Replacement lists are compared as preprocessing tokens (white space ignored outside
literals).  A difference that shows with no include at all is a predefine of the compiler ("predefine")."""
import re
import sys
from collections import defaultdict
from pathlib import Path

M = Path(__file__).resolve().parent
CM = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/base-tree/src/backend/config_macros.cpp")
LISTED = {m.group(1): m.group(2) for m in re.finditer(r'^\s*\{"([A-Za-z_0-9]+)", ([A-H])\},', CM.read_text(), re.M)}
HEADERS = (M / "headers.txt").read_text().split("\n")[:-1]
TOKEN = re.compile(r'(?:u8|[uUL])?"(?:\\.|[^"\\])*"|(?:u8|[uUL])?\'(?:\\.|[^\'\\])*\'|\.?\d(?:[eEpP][+-]|\'?[A-Za-z0-9_.])*'
                   r'|[A-Za-z_$][A-Za-z0-9_$]*|<<=|>>=|<=>|->\*|\.\.\.|##|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[+\-*/%&|^]=|\.\*|\S')


def load(reader, h):
    p = M / "dump" / f"{reader}.{'none' if h == '(none)' else h}.txt"
    if not p.exists():
        return None
    d = {}
    for line in p.read_text(errors="replace").split("\n"):
        m = re.match(r"#define ([A-Za-z_$][A-Za-z0-9_$]*)(\(([^)]*)\))?(?: (.*))?$", line)
        if not m:
            if line.strip():
                d.setdefault("!unparsed", []).append(line)
            continue
        params = None if m.group(2) is None else tuple(x.strip().replace("__VA_ARGS__...", "...") for x in m.group(3).split(","))
        d[m.group(1)] = (params, tuple(TOKEN.findall(m.group(4) or "")), (m.group(2) or "") + " " + (m.group(4) or ""))
    return d


def public(n):
    return n != "!unparsed" and (not n.startswith("_") or n.startswith("__cpp_lib_"))


def own(n):
    return n.startswith(("CERASTES_", "cerastes_", "VLIBC_"))


def listed(n):
    return LISTED.get(n, "unlisted")


def compare(lib, variant):
    """variant: "fe" (no vlibc) or "fev" (with vlibc, the headers that reach <stdlib.h>/<string.h>)."""
    readers = [f"{variant}.{lib}", f"clang.{lib}"] + ([] if lib == "libcxx" else [f"gxx.{lib}"])
    names = ["fe", "clang", "gxx"][: len(readers)]
    base = [load(r if not r.startswith("fev.") else "fe." + lib, "(none)") for r in readers]
    found = defaultdict(lambda: defaultdict(list))  # name -> category -> [header]
    values = {}
    done, ownset, unparsed = 0, set(), []
    for h in HEADERS:
        ds = [load(r, h) for r in readers]
        if any(d is None for d in ds):
            continue
        done += 1
        for d, r in zip(ds, readers):
            unparsed += [(r, h, x) for x in d.get("!unparsed", [])]
        for n in set().union(*ds):
            if not public(n):
                continue
            if own(n):
                ownset.add(n)
                continue
            vs = [d.get(n) for d in ds]
            have = [v is not None for v in vs]
            if not all(have):
                if sum(have) == 1:
                    cat = "only " + names[have.index(True)]
                else:
                    cat = "missing in " + names[have.index(False)]
            else:
                keys = [(v[0], v[1]) for v in vs]
                if len(set(keys)) == 1:
                    continue
                if len(keys) == 3 and len(set(keys)) == 2:
                    odd = [i for i in range(3) if keys.count(keys[i]) == 1][0]
                    cat = f"other text, {names[odd]} alone"
                elif len(keys) == 3:
                    cat = "other text, all three differ"
                else:
                    cat = "other text"
            found[n][cat].append(h)
            values.setdefault((n, cat), [v[2] if v else "-" for v in vs])
    rows = []
    for n in sorted(found):
        for cat, hs in sorted(found[n].items()):
            pre = "predefine" if "(none)" in hs else "header"
            rows.append((n, cat, listed(n), pre, values[(n, cat)], hs))
    out = M / f"{variant}.{lib}.tsv"
    with out.open("w") as o:
        o.write("name\tcategory\tlist\tfrom\t" + "\t".join(names) + "\tn headers\theaders\n")
        for n, cat, lst, pre, vals, hs in rows:
            o.write("\t".join([n, cat, lst, pre] + [v[:160] for v in vals] + [str(len(hs)), " ".join(hs)]) + "\n")
    cats = defaultdict(lambda: [0, 0])
    for n, cat, lst, pre, vals, hs in rows:
        cats[cat][lst == "unlisted"] += 1
    unl = sorted({r[0] for r in rows if r[2] == "unlisted"})
    print(f"== {variant}.{lib}: {done} units; {len(rows)} (name, category) rows; {len(unl)} unlisted names; own names {len(ownset)}; unparsed lines {len(unparsed)}")
    for cat in sorted(cats):
        print(f"   {cat:36} listed {cats[cat][0]:3}  unlisted {cats[cat][1]:3}")
    for x in unparsed[:3]:
        print("   unparsed:", x)
    return rows


def versions(reader, a, b):
    """Public names after a header with library a and not with library b (per header, then as a union)."""
    only = {a: defaultdict(list), b: defaultdict(list)}
    text = defaultdict(list)
    allv = {a: set(), b: set()}
    done = 0
    for h in HEADERS:
        da, db = load(f"{reader}.{a}", h), load(f"{reader}.{b}", h)
        if da is None or db is None:
            continue
        done += 1
        pa = {n for n in da if public(n) and not own(n)}
        pb = {n for n in db if public(n) and not own(n)}
        allv[a] |= pa
        allv[b] |= pb
        for n in pa - pb:
            only[a][n].append(h)
        for n in pb - pa:
            only[b][n].append(h)
        for n in pa & pb:
            if da[n][:2] != db[n][:2]:
                text[n].append(h)
    print(f"== {reader}: {a} against {b}: {done} units; names present after a header only with {a}: {len(only[a])} "
          f"(after no header of {b}: {len(allv[a] - allv[b])}); only with {b}: {len(only[b])} (after no header of {a}: {len(allv[b] - allv[a])}); other text: {len(text)}")
    with (M / f"versions.{reader}.{a}-{b}.tsv").open("w") as o:
        for tag, d in ((f"only {a}", only[a]), (f"only {b}", only[b]), ("other text", text)):
            for n in sorted(d):
                never = "never" if (tag == f"only {a}" and n not in allv[b]) or (tag == f"only {b}" and n not in allv[a]) else ""
                o.write(f"{n}\t{tag}\t{never}\t{listed(n)}\t{len(d[n])}\t{' '.join(d[n])}\n")


if __name__ == "__main__":
    print(f"closed list: {len(LISTED)} names")
    for lib in ("s16", "s15", "s14", "libcxx"):
        compare(lib, "fe")
        compare(lib, "fev")
    for reader in ("fe", "clang", "gxx"):
        versions(reader, "s15", "s16")
    for reader in ("fe", "clang", "gxx"):
        versions(reader, "s14", "s16")
