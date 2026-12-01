# usage: python3 -B mutalloc.py <lintdir> <out> <file>...   (audit L3, checklist 4): MULTI-LINE mutants of the trusted allocation `alloc_arr_struct_*` with a matrix leaf and of its zero fill, on real text
import sys, re, os, importlib.util, collections
from pathlib import Path
from multiprocessing import Pool
lintdir, out = sys.argv[1], sys.argv[2]
def load():
    sys.path.insert(0, str(Path(lintdir) / "scripts"))
    spec = importlib.util.spec_from_file_location("lvx", str(Path(lintdir) / "scripts" / "lint_viper.py"))
    m = importlib.util.module_from_spec(spec); sys.modules["lvx"] = m; spec.loader.exec_module(m); return m
_m = None
T3 = re.compile(r"loc\(member\(loc\(member\(loc\(block_of\(r\), k\), (\d+)\), j\), 0\), l\)")
def span(L, name):
    a = next((i for i, l in enumerate(L) if l.startswith(f"method {name}(")), None)
    if a is None: return None
    b = next(i for i in range(a, len(L)) if L[i].strip().startswith("decreases"))
    return a, b
def swap_members(l, x, y):
    return re.sub(r"(loc\(block_of\(r\), k\), )(\d+)\)", lambda m: m.group(1) + (str(y) if m.group(2) == str(x) else str(x) if m.group(2) == str(y) else m.group(2)) + ")", l)
def run(f):
    global _m
    if _m is None: _m = load()
    text = Path(f).read_text(); mp = Path(f + ".map"); map_text = mp.read_text() if mp.is_file() else None
    L = text.split("\n"); res = []
    if _m.lint_vpr(text, map_text, "F", "F.map"): return f, None
    for an in [l.split()[1].split("(")[0] for l in L if l.startswith("method alloc_arr_struct_")]:
        A = span(L, an); Z = span(L, "zero_arr_" + an[len("alloc_arr_"):])
        rows3 = [i for i in range(A[0], A[1]) if "forall k: Int, j: Int, l: Int" in L[i]]
        if not rows3: continue
        mm = int(T3.search(L[rows3[0]]).group(1))
        R = int(re.search(r"\(j < (\d+)\)", L[rows3[0]]).group(1)); C = int(re.search(r"\(l < (\d+)\)", L[rows3[0]]).group(1))
        lens = next(i for i in range(A[0], A[1]) if "{ loc(block_of(r), k) }" in L[i])
        members = sorted({int(x) for x in re.findall(r"len\(member\(loc\(block_of\(r\), k\), (\d+)\)\)", L[lens])})
        others = [o for o in members if o != mm]
        zr = list(range(Z[0], Z[1])) if Z else []
        ar = list(range(A[0], A[1]))
        body3 = [i for i in range(len(L)) if i not in ar and i not in zr and "forall k: Int, j: Int, l: Int" in L[i]]
        def emit(name, edits):
            M = L[:]; ch = False
            for i, nl in edits.items():
                if nl != M[i]: ch = True
                M[i] = nl
            if not ch: return
            p = _m.lint_vpr("\n".join(M), map_text, "F", "F.map")
            res.append((name, len(p), sorted({int(x.split(":")[1]) for x in p})[:3], an))
        def cC(l, d=1): return l.replace(f"(l < {C})", f"(l < {C + d})").replace(f"0)) == {C}))", f"0)) == {C + d}))") if ("j: Int, l: Int" in l or "{ loc(block_of(r), k) }" in l) else l
        def cR(l, d=1):
            if "j: Int, l: Int" in l: return l.replace(f"(j < {R})", f"(j < {R + d})")
            if "{ loc(block_of(r), k) }" in l:
                l = re.sub(rf"(len\(member\(loc\(block_of\(r\), k\), {mm}\)\) == ){R}\)", rf"\g<1>{R + d})", l)
                return re.sub(rf"(\(\(0 <= (\w+)\) && \(\2 < ){R}\)\)", rf"\g<1>{R + d}))", l)
            return l
        for o in others:
            emit(f"A1 members {mm}<->{o} swapped throughout the allocation only", {i: swap_members(L[i], mm, o) for i in ar})
            if Z: emit(f"A2 members swapped throughout the allocation and the zero fill", {i: swap_members(L[i], mm, o) for i in ar + zr})
            emit("I  only the ROWS' members swapped (length facts as emitted)", {i: swap_members(L[i], mm, o) for i in ar if i != lens})
        emit("B1 C+1 throughout the allocation only (rows and nested fact)", {i: cC(L[i]) for i in ar})
        if Z: emit("B2 C+1 throughout the allocation and the zero fill", {i: cC(L[i]) for i in ar + zr})
        emit("B3 C+1 throughout the allocation, the zero fill and every body row", {i: (cC(L[i]) if i in ar or i in zr else L[i].replace(f"(l < {C})", f"(l < {C + 1})")) for i in ar + zr + body3})
        emit("C1 R+1 throughout the allocation only (rows, member length, nested range)", {i: cR(L[i]) for i in ar})
        if Z: emit("C2 R+1 throughout the allocation and the zero fill", {i: cR(L[i]) for i in ar + zr})
        emit("C3 R+1 throughout the allocation, the zero fill and every body row", {i: (cR(L[i]) if i in ar or i in zr else L[i].replace(f"(j < {R})", f"(j < {R + 1})")) for i in ar + zr + body3})
        if R != C:
            emit("C4 R and C exchanged throughout the allocation only", {i: cR(cC(L[i], R - C), C - R) if False else L[i].replace(f"(j < {R})", "(j < @C)").replace(f"(l < {C})", f"(l < {R})").replace("(j < @C)", f"(j < {C})") for i in rows3})
        emit("G  member length R+1 and nested range R+1, rows unchanged", {lens: cR(L[lens])})
        emit("H  C+1 in the nested fact and in the two permission rows, not in the `!flag` row", {i: cC(L[i]) for i in [lens] + rows3[:2]})
        nd = next((i for i in rows3 if "==> (!" in L[i]), None)
        if Z and nd is not None:
            zf = next((i for i in zr if "j: Int, l: Int" in L[i] and L[i].rstrip().endswith(".d_" + L[nd].rstrip(")").rsplit(".d_", 1)[1]) and "acc(" not in L[i] and "==> (!" not in L[i]), None)
            if zf is not None:
                emit("D  the allocation's `!flag` row and the zero fill's flag row exchanged", {nd: L[zf], zf: L[nd]})
        if nd is not None:
            emit("D2 the allocation's `!flag` row states the flag SET", {nd: L[nd].replace("==> (!", "==> (").replace("==> (loc", "==> (loc")})
            emit("D3 the allocation's `!flag` row without the negation or parentheses", {nd: re.sub(r"==> \(!(.*)\)$", r"==> \1", L[nd])})
        emit("E  the value permission row twice, no flag permission row", {rows3[1]: L[rows3[0]]})
        emit("M  the flag permission row as a TWO-binder row over the member", {rows3[1]: re.sub(r"forall k: Int, j: Int, l: Int :: \{ [^{}]* \} \(\(\(\((0 <= k)\) && \((k < n)\)\) && \(\((0 <= j)\) && \((j < \d+)\)\)\) && \(\(0 <= l\) && \(l < \d+\)\)\) ==> acc\(.*\.(d_\w+)\)$", rf"forall k: Int, j: Int :: {{ loc(member(loc(block_of(r), k), {mm}), j) }} (((0 <= k) && (k < n)) && ((0 <= j) && (j < {R}))) ==> acc(loc(member(loc(block_of(r), k), {mm}), j).\5)", L[rows3[1]])})
        emit("N  the nested fact's member is another member's", {lens: re.sub(rf"(forall (\w+): Int :: \{{ loc\(member\(loc\(block_of\(r\), k\), ){mm}(\), \2\) \}}.*?loc\(member\(loc\(block_of\(r\), k\), ){mm}(\), \2\), 0\)\))", rf"\g<1>{others[0] if others else 9}\g<3>{others[0] if others else 9}\g<4>", L[lens])})
        emit("O  the nested fact's binder is `j`", {lens: re.sub(r"\bk1\b", "j", L[lens])})
        emit("P  `ensures false` in place of the liveness clause", {next(i for i in ar if "lvloc(block_of(r)) ==" in L[i]): "  ensures false"})
    return f, res
if __name__ == "__main__":
    files = sys.argv[3:]
    with Pool(int(os.environ.get("J", "32"))) as pool:
        res = pool.map(run, files, chunksize=1)
    tab = collections.OrderedDict(); ex = {}; skipped = 0
    for f, rows in res:
        if rows is None: skipped += 1; continue
        for name, n, at, an in rows:
            key = re.sub(r"members \d+<->\d+", "members m<->o", name)
            t = tab.setdefault(key, [0, 0]); t[0] += 1; t[1] += (n == 0)
            if n == 0: ex.setdefault(key, f"{f} ({an})")
    print(f"files: {len(res) - skipped} with a clean base, {skipped} skipped")
    for k in sorted(tab): print(f"  {k:82} mutants {tab[k][0]:4}  CLEAN {tab[k][1]:4}  {ex.get(k, '')[-70:]}")
