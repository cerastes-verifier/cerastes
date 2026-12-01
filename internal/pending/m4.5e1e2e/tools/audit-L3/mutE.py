# usage: python3 -B mutE.py <lintdir> <binders: 3|2> <out> <file>...   (audit L3: in-memory mutation of real body rows; nothing is written but <out>)
# For each file: the base must be clean; each body row (invariant/assert/exhale) with <binders> bound variables over a leaf of an array of structures is mutated by every operator that applies;
# a mutant is REFUSED when the lint reports a problem, AT-LINE when one is reported at the mutated line.
import sys, re, os, importlib.util, collections
from pathlib import Path
from multiprocessing import Pool
lintdir, binders, out = sys.argv[1], int(sys.argv[2]), sys.argv[3]
files = sys.argv[4:]

def load():
    sys.path.insert(0, str(Path(lintdir) / "scripts"))
    spec = importlib.util.spec_from_file_location("lint_viper_x", str(Path(lintdir) / "scripts" / "lint_viper.py"))
    mod = importlib.util.module_from_spec(spec); sys.modules["lint_viper_x"] = mod; spec.loader.exec_module(mod)
    return mod

if binders == 3:
    CELL = re.compile(r"loc\(member\(loc\(member\(loc\(block_of\((?P<x>\w+)\), k\), (?P<m>\d+)\), j\), 0\), l\)")
    HEAD = "forall k: Int, j: Int, l: Int ::"
    def cell(x, m): return f"loc(member(loc(member(loc(block_of({x}), k), {m}), j), 0), l)"
else:
    CELL = re.compile(r"loc\(member\(loc\(block_of\((?P<x>\w+)\), k\), (?P<m>\d+)\), j\)")
    HEAD = "forall k: Int, j: Int ::"
    def cell(x, m): return f"loc(member(loc(block_of({x}), k), {m}), j)"

def row_kind(body):
    if "old[" in body and "==> (" in body and ".v_" in body.split("==>")[-1]: return "keptvalue"
    if "old[" in body: return "keptflag"
    if re.search(r"==> acc\(", body): return "acc"
    if "<=" in body.split("==>")[-1]: return "range"
    return "other"

def split_impl(body):
    # HEAD { trig } ANTE ==> CONS  (top-level `==>`)
    m = re.match(r"^(forall [^:]*(?:: Int, \w+)*: Int :: \{ [^{}]* \} )(.*)$", body)
    if not m: return None
    rest = m.group(2); depth = 0
    for i, c in enumerate(rest):
        if c == "(": depth += 1
        elif c == ")": depth -= 1
        elif depth == 0 and rest.startswith(" ==> ", i):
            return m.group(1), rest[:i], rest[i + 5:]
    return None

def mutants(kw, body, perm_vars, other_m):
    """(operator, new body) list"""
    out = []
    cm = CELL.search(body)
    x, m = cm.group("x"), cm.group("m")
    C = cell(x, m)
    kind = row_kind(body)
    parts = split_impl(body)
    # member index
    out.append(("member_other", body.replace(C, cell(x, other_m))))
    out.append(("member_unstated7", body.replace(C, cell(x, 7))))
    if parts:
        head, ante, cons = parts
        out.append(("member_cons_only", head + ante + " ==> " + cons.replace(C, cell(x, other_m))))
        out.append(("member_trigger_only", head.replace(C, cell(x, other_m)) + ante + " ==> " + cons))
    # counts
    for v in (["k", "j", "l"] if binders == 3 else ["k", "j"]):
        mm = re.search(rf"\({v} < (\d+)\)", body)
        if mm:
            n = int(mm.group(1))
            out.append((f"count_{v}+1", body.replace(f"({v} < {n})", f"({v} < {n + 1})", 1)))
            if n > 1: out.append((f"count_{v}-1", body.replace(f"({v} < {n})", f"({v} < {n - 1})", 1)))
            out.append((f"count_{v}_le", body.replace(f"({v} < {n})", f"({v} <= {n})", 1)))
        if f"(0 <= {v})" in body:
            out.append((f"lo_{v}_1", body.replace(f"(0 <= {v})", f"(1 <= {v})", 1)))
            out.append((f"lo_{v}_neg", body.replace(f"(0 <= {v})", f"((-1) <= {v})", 1)))
    # amounts
    am = re.search(r"acc\((" + re.escape(C) + r"\.[vd]_[\w$']+)\)$", body)
    if am:
        for name, amt in [("amount_half", "1/2"), ("amount_wildcard", "wildcard"), ("amount_write", "write"), ("amount_none", "none")] + [("amount_permvar", p) for p in perm_vars[:1]]:
            out.append((name, body[:am.start()] + f"acc({am.group(1)}, {amt})"))
        f = am.group(1).rsplit(".", 1)[1]
        g = ("d" if f[0] == "v" else "v") + f[1:]
        out.append(("field_swap_vd", body[:am.start()] + f"acc({C}.{g})"))
        out.append(("field_lv", body[:am.start()] + f"acc({C}.lv)"))
    # guards
    out.append(("guard_true_prefix", f"(0 <= 0) ==> ({body})"))
    out.append(("guard_null_prefix", f"({x} != null) ==> ({body})"))
    if parts:
        head, ante, cons = parts
        out.append(("ante_extra_k_ne_0", f"{head}({ante} && (k != 0)) ==> {cons}"))
        out.append(("ante_extra_flag_other", f"{head}({ante} && {cell(x, m)}.d_int) ==> {cons}") if kind == "acc" else ("ante_extra_true", f"{head}({ante} && (0 <= 0)) ==> {cons}"))
        # regrouped implication (round A2's finding 5, on a body row)
        lm = re.search(r" && \(\(0 <= l\) && \(l < (\d+)\)\)\)$", ante) if binders == 3 else re.search(r" && \(\(0 <= j\) && \(j < (\d+)\)\)\)$", ante)
        if lm and kind == "acc":
            v = "l" if binders == 3 else "j"
            out.append(("regroup_last_range", f"{head}{ante[:lm.start()]} && (0 <= {v})) && (({v} < {lm.group(1)}) ==> {cons})"))
    if kind == "keptflag" and parts:
        head, ante, cons = parts
        om = re.search(r" && old\[(\w+)\]\(" + re.escape(C) + r"\.(d_[\w$']+)\)\)$", ante)
        if om:
            base = ante[:om.start()]
            assert base.startswith("(")
            out.append(("kept_drop_old", f"{head}{base[1:]} ==> {cons}"))
            out.append(("kept_label_other", body.replace(f"old[{om.group(1)}]", "old[lh_9]")))
            out.append(("kept_old_plain", body.replace(f"old[{om.group(1)}](", "old(")))
            out.append(("kept_old_negated", body.replace(f"old[{om.group(1)}]({C}.{om.group(2)})", f"(!old[{om.group(1)}]({C}.{om.group(2)}))")))
            out.append(("kept_old_other_member", f"{head}{base} && old[{om.group(1)}]({cell(x, other_m)}.{om.group(2)})) ==> {cons}"))
            out.append(("kept_old_now", f"{head}{base} && {C}.{om.group(2)}) ==> {cons}"))
            out.append(("kept_cons_negated", f"{head}{ante} ==> (!{cons})"))
            out.append(("kept_cons_other_member", f"{head}{ante} ==> {cons.replace(C, cell(x, other_m))}"))
            out.append(("kept_cons_true", f"{head}{ante} ==> true"))
            out.append(("kept_to_value_zero", f"{head}{ante} ==> ({C}.v_{om.group(2)[2:]} == 0)"))
    if kind == "range" and parts:
        head, ante, cons = parts
        fm = re.search(r" && " + re.escape(C) + r"\.(d_[\w$']+)\)$", ante)
        if fm:
            base = ante[:fm.start()]
            out.append(("range_drop_flag", f"{head}{base[1:]} ==> {cons}"))
            out.append(("range_flag_negated", f"{head}{base} && (!{C}.{fm.group(1)})) ==> {cons}"))
            out.append(("range_flag_other_member", f"{head}{base} && {cell(x, other_m)}.{fm.group(1)}) ==> {cons}"))
        hm = re.search(r"<= (\d+)\)\)$", cons)
        if hm:
            out.append(("range_hi_0", cons and f"{head}{ante} ==> {cons[:hm.start()]}<= 0))"))
            out.append(("range_hi_minus1", f"{head}{ante} ==> {cons[:hm.start()]}<= {int(hm.group(1)) - 1}))"))
        lm = re.match(r"^\(\(\(-(\d+)\) <= ", cons)
        if lm:
            out.append(("range_lo_0", f"{head}{ante} ==> ((0 <= " + cons[lm.end():]))
    if kind == "keptvalue" and parts:
        head, ante, cons = parts
        om = re.search(r"old\[(\w+)\]\(", cons)
        out.append(("keptv_label_other", f"{head}{ante} ==> {cons.replace(om.group(0), 'old[lh_9](')}"))
        out.append(("keptv_old_plain", f"{head}{ante} ==> {cons.replace(om.group(0), 'old(')}"))
        out.append(("keptv_plus1", f"{head}{ante} ==> ({cons[1:-1]} + 1)"))
        out.append(("keptv_old_other_member", f"{head}{ante} ==> " + re.sub(r"old\[(\w+)\]\(" + re.escape(C), lambda mm: f"old[{mm.group(1)}]({cell(x, other_m)}", cons)))
        out.append(("keptv_neq", f"{head}{ante} ==> {cons.replace(' == ', ' != ')}"))
        out.append(("keptv_const", f"{head}{ante} ==> ({C}.v_int == 0)"))
    seen = set(); res = []
    for op, nb in out:
        if nb != body and (op, nb) not in seen:
            seen.add((op, nb)); res.append((op, nb))
    return res

_mod = None
def run(args):
    global _mod
    if _mod is None: _mod = load()
    f = args
    text = Path(f).read_text()
    mapf = Path(f + ".map")
    map_text = mapf.read_text() if mapf.is_file() else None
    base = _mod.lint_vpr(text, map_text, "F", "F.map")
    lines = text.split("\n")
    if base:
        return f, None, len(base)
    perm_vars = re.findall(r"var (\w+): Perm", text)
    struct_arrays = set(re.findall(r"(\w+) := " + os.environ.get("ALLOCPFX", "alloc_arr_struct_") + r"\w+\(", text))
    results = []
    for i, l in enumerate(lines):
        mm = re.match(r"^(\s*)(invariant|assert|exhale)\s+(forall .*)$", l)
        if not mm or not mm.group(3).startswith(HEAD): continue
        body = mm.group(3)
        cm = CELL.search(body)
        if not cm or cm.group("x") not in struct_arrays: continue
        ms = sorted({int(x.group("m")) for x in CELL.finditer(text)})
        other_m = next((str(q) for q in ([0, 1, 2]) if str(q) != cm.group("m")), "0")
        for op, nb in mutants(mm.group(2), body, perm_vars, other_m):
            nl = lines[:]; nl[i] = f"{mm.group(1)}{mm.group(2)} {nb}"
            probs = _mod.lint_vpr("\n".join(nl), map_text, "F", "F.map")
            at = any(p.startswith(f"F:{i + 1}: ") for p in probs)
            results.append((mm.group(2), row_kind(body), op, i + 1, len(probs), at, probs[0][:200] if probs else ""))
    return f, results, 0

if __name__ == "__main__":
    with Pool(int(os.environ.get("J", "32"))) as pool:
        res = pool.map(run, files, chunksize=1)
    tab = collections.OrderedDict(); clean = []; unclean_base = []; nfiles = 0
    with open(out, "w") as o:
        for f, results, nb in res:
            if results is None:
                unclean_base.append((f, nb)); continue
            nfiles += 1
            for kw, kind, op, ln, n, at, first in results:
                key = (kw, kind, op)
                t = tab.setdefault(key, [0, 0, 0])
                t[0] += 1; t[1] += (n > 0); t[2] += at
                o.write(f"{'REFUSED' if n else 'CLEAN'}\t{'AT' if at else '--'}\t{kw}\t{kind}\t{op}\t{f}:{ln}\t{first}\n")
                if n == 0: clean.append((kw, kind, op, f, ln))
    print(f"files with a clean base: {nfiles}; base files not clean (skipped): {len(unclean_base)}")
    for f, nb in unclean_base[:5]: print("  unclean base:", f, nb)
    print(f"{'kw':10}{'row kind':10}{'operator':26}{'mutants':>8}{'refused':>8}{'at line':>8}{'CLEAN':>7}")
    tot = [0, 0, 0]
    for (kw, kind, op), (n, r, a) in sorted(tab.items()):
        print(f"{kw:10}{kind:10}{op:26}{n:8}{r:8}{a:8}{n - r:7}")
        tot[0] += n; tot[1] += r; tot[2] += a
    print(f"TOTAL mutants {tot[0]} refused {tot[1]} at-line {tot[2]} clean {tot[0] - tot[1]}")
    for c in clean[:40]: print("  CLEAN:", c)
