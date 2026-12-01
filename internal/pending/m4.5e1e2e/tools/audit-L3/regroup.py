# usage: python3 -B regroup.py <lintdir> <out> <dir-or-file>...   (audit L3, round A2's finding 5 generalized)
# For every file whose base is clean: each `requires`/`ensures` clause of each BODILESS trusted method (alloc_*, zero_arr_*, copy_arr_*, program_start) is regrouped, one clause at a time, three ways:
#   R1  `Q :: {T} (X && Y) ==> C`        ->  `Q :: {T} X && (Y ==> C)`          (the last range conjunct leaves the antecedent: the left ranges are then asserted for every instantiation)
#   R3  `Q :: {T} A ==> (B && C)`        ->  `Q :: {T} (A ==> B) && C`          (the last conjunct of the consequent leaves the implication: it is stated outside the range)
#   R4  `(A && B) && C` (no quantifier at the top) -> unchanged tokens, `A && (B && C)`: an EQUIVALENT regrouping (control: says whether the rule compares grouping at all)
# The tokens and their order never change.  A mutant that lints clean is a trusted clause whose grouping the lint does not compare.
import sys, re, os, importlib.util, collections
from pathlib import Path
from multiprocessing import Pool
lintdir, out = sys.argv[1], sys.argv[2]
def load():
    sys.path.insert(0, str(Path(lintdir) / "scripts"))
    spec = importlib.util.spec_from_file_location("lvx", str(Path(lintdir) / "scripts" / "lint_viper.py"))
    m = importlib.util.module_from_spec(spec); sys.modules["lvx"] = m; spec.loader.exec_module(m); return m
_m = None
KINDS = ("alloc_arr_struct", "zero_arr_struct", "alloc_arr_row", "alloc_arr_mat", "zero_arr_row", "zero_arr_mat", "alloc_arr_", "zero_arr_", "copy_arr_", "alloc_struct_", "alloc_", "program_start")
def kind(name):
    for p in KINDS:
        if name.startswith(p): return p
    return None
def top_split(s, op):
    """index of the LAST top-level occurrence of ` op ` in s, or -1"""
    depth = 0; last = -1
    for i, c in enumerate(s):
        if c in "([{": depth += 1
        elif c in ")]}": depth -= 1
        elif depth == 0 and s.startswith(f" {op} ", i): last = i
    return last
def strip1(s):
    s = s.strip()
    if s.startswith("(") and s.endswith(")"):
        depth = 0
        for i, c in enumerate(s):
            if c == "(": depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0 and i != len(s) - 1: return None
        return s[1:-1]
    return None
def variants(clause):
    out = []
    m = re.match(r"^(forall [^:]*(?:: Int, \w+)*: Int :: \{ [^{}]* \} )(.*)$", clause)
    if m:
        head, rest = m.groups()
        i = top_split(rest, "==>")
        if i >= 0:
            ante, cons = rest[:i], rest[i + 5:]
            a = strip1(ante)
            if a is not None:
                j = top_split(a, "&&")
                if j >= 0: out.append(("R1", f"{head}{a[:j]} && ({a[j + 4:]} ==> {cons})"))
            c = strip1(cons)
            if c is not None:
                j = top_split(c, "&&")
                if j >= 0: out.append(("R3", f"{head}({ante} ==> {c[:j]}) && {c[j + 4:]}"))
    else:
        j = top_split(clause, "&&")
        if j >= 0:
            left = strip1(clause[:j])
            if left is not None:
                k = top_split(left, "&&")
                if k >= 0: out.append(("R4", f"{left[:k]} && ({left[k + 4:]} && {clause[j + 4:]})"))
    return out
def run(f):
    global _m
    if _m is None: _m = load()
    text = Path(f).read_text(); mp = Path(f + ".map"); map_text = mp.read_text() if mp.is_file() else None
    try:
        src = _m.split_source(text); decls = _m.declarations(src)
    except Exception:
        return f, None, []
    if _m.lint_vpr(text, map_text, "F", "F.map"): return f, "unclean", []
    lines = text.split("\n"); res = []
    for d in decls:
        k = kind(d.name) if d.kind == "method" and not d.has_body else None
        if k is None: continue
        for n in range(d.line + 1, (d.end_line or d.line) + 1):
            mm = re.match(r"^(\s*(?:requires|ensures) )(.*)$", lines[n - 1])
            if not mm: continue
            for tag, nc in variants(mm.group(2)):
                nl = lines[:]; nl[n - 1] = mm.group(1) + nc
                p = _m.lint_vpr("\n".join(nl), map_text, "F", "F.map")
                res.append((k, tag, d.name, n, len(p)))
    return f, "ok", res
if __name__ == "__main__":
    files = []
    for p in sys.argv[3:]:
        pp = Path(p)
        files += sorted(str(x) for x in pp.rglob("*.vpr") if not x.name.startswith("._")) if pp.is_dir() else [str(pp)]
    with Pool(int(os.environ.get("J", "48"))) as pool:
        res = pool.map(run, files, chunksize=2)
    tab = collections.Counter(); ex = {}; st = collections.Counter()
    with open(out, "w") as o:
        for f, status, rows in res:
            st[status] += 1
            for k, tag, name, n, np_ in rows:
                tab[(k, tag, "n")] += 1
                if np_ == 0:
                    tab[(k, tag, "clean")] += 1; ex.setdefault((k, tag), f"{f}:{n}"); o.write(f"CLEAN\t{k}\t{tag}\t{name}\t{f}:{n}\n")
    print("files:", dict(st))
    print(f"{'method kind':18}{'regrouping':11}{'mutants':>8}{'CLEAN':>7}")
    for k, tag in sorted({x[:2] for x in tab}):
        print(f"{k:18}{tag:11}{tab[(k, tag, 'n')]:8}{tab[(k, tag, 'clean')]:7}   {ex.get((k, tag), '')}")
