#!/usr/bin/env python3
"""S59 second group: a parametric generator (any structures, nodes with links and payloads) of hand-written-style Viper
for record 0073's shapes (items 2 to 14).  Same emitted style as lib.py (first group).  No inhale, no assume.
Body comments never start with `twin:`, `expect:` or `mode:` (run_tests.py reads those as header lines).
"""
import os
import re

OUT = os.path.dirname(os.path.abspath(__file__))


class Mem:
    def __init__(self, name, kind, tgt=None):
        self.name, self.kind, self.tgt = name, kind, tgt  # kind: 'link' | 'pay' | 'int' | 'ptr' (non-owning)


class St:
    def __init__(self, name, sid, mems):
        self.name, self.sid, self.mems = name, sid, mems

    @property
    def pred(self):
        return f"PL_{self.name}__{self.sid}"

    @property
    def tag(self):
        return f"struct_{self.sid}_{self.name}"

    def links(self):
        return [k for k, m in enumerate(self.mems) if m.kind == "link"]

    def pays(self):
        return [k for k, m in enumerate(self.mems) if m.kind == "pay"]


class U:
    """a universe of structures"""
    def __init__(self, *structs):
        self.by = {s.name: s for s in structs}
        self.list = list(structs)
        for s in structs:
            for m in s.mems:
                if m.tgt is not None and isinstance(m.tgt, str):
                    m.tgt = self.by[m.tgt]

    def __getitem__(self, n):
        return self.by[n]


def pt(T):
    return f"ptr_struct_{T.sid}_{T.name}"


def vf(S, k):
    m = S.mems[k]
    return "v_int" if m.kind == "int" else f"v_{pt(m.tgt)}"


def df(S, k):
    m = S.mems[k]
    return "d_int" if m.kind == "int" else f"d_{pt(m.tgt)}"


def cell(a, k):
    return f"loc(member({a}, {k}), 0)"


def cv(a, S, k):
    return f"{cell(a, k)}.{vf(S, k)}"


def cd(a, S, k):
    return f"{cell(a, k)}.{df(S, k)}"


def LV(a):
    return f"lvloc(block_of({a})).lv"


def TOK(a):
    return f"loc(block_of({a}), (-1)).tok"


def conj(parts):
    return "(" + " && ".join(f"({p})" for p in parts) + ")"


def wfp(a):
    return (f"(({a} == null) || ((({a} == loc(block_of({a}), offset_of({a}))) && (0 <= offset_of({a}))) && "
            f"(offset_of({a}) <= len(block_of({a})))))")


def mlens(a, S):
    return " && ".join(f"(len(member({a}, {k})) == 1)" for k in range(len(S.mems)))


def lens(a, S):
    return f"((len(block_of({a})) == 1) && ({mlens(a, S)}))"


def sz(a, S):
    return f"((({a} != null) && (offset_of({a}) < len(block_of({a})))) ==> ({mlens(a, S)}))"


def wfs(a, S):
    return f"{wfp(a)} && {sz(a, S)}"


def rng(e):
    return f"((((-2147483648)) <= {e}) && ({e} <= 2147483647))"


def cellwf(a, S, k):
    """what `d ==>` of the cell k says of its value"""
    m = S.mems[k]
    if m.kind == "int":
        return rng(cv(a, S, k))
    return f"({wfs(cv(a, S, k), m.tgt)})"


def unit(a, T):
    return f"acc({T.pred}({a}), write) && (({a} != null) ==> acc({LV(a)}, write))"


def cells_clause(a, S):
    parts = []
    for k in range(len(S.mems)):
        parts.append(f"acc({cv(a, S, k)})")
        parts.append(f"acc({cd(a, S, k)})")
        parts.append(f"{cd(a, S, k)} ==> {cellwf(a, S, k)}")
    return parts


def block_atom(a, S, lv, flags):
    """flags: 'all' (every d), 'none', 'links' (the d of the link members)"""
    parts = [f"{a} != null", wfp(a), f"offset_of({a}) == 0", f"acc({TOK(a)})", f"{TOK(a)}",
             f"lvloc(block_of({a})) == loc(block_of({a}), (-2))"]
    if lv:
        parts.append(f"acc({LV(a)})")
    parts.append(lens(a, S))
    parts += cells_clause(a, S)
    if flags == "all":
        parts += [cd(a, S, k) for k in range(len(S.mems))]
    elif flags == "links":
        parts += [cd(a, S, k) for k in S.links()]
    return conj(parts)


def predicate_decl(S, note=""):
    p = "p"
    parts = [f"{p} != null", wfp(p), f"offset_of({p}) == 0", f"acc({TOK(p)})", f"{TOK(p)}",
             f"lvloc(block_of({p})) == loc(block_of({p}), (-2))", lens(p, S)]
    parts += cells_clause(p, S)
    parts += [cd(p, S, k) for k in range(len(S.mems))]
    for k, m in enumerate(S.mems):
        if m.kind == "link":
            parts.append(unit(cv(p, S, k), m.tgt))
        elif m.kind == "pay":
            r = cv(p, S, k)
            parts.append(f"({r} != null) ==> {block_atom(r, m.tgt, True, 'all')}")
    return (f"// C/C++ predicate `struct {S.name}` (cerastes's own node predicate, record 0073 item 2; nullable; the block atom, "
            f"then per owning member in declaration order a nested unit (link) or a guarded block clause (payload)){note}\n"
            f"predicate {S.pred}(p: Ref) {{\n  (p != null) ==> {conj(parts)}\n}}\n")


def fields_header(uni, structs_ptr=None):
    ptrs = []
    for S in uni.list:
        for m in S.mems:
            if m.tgt is not None and m.tgt not in ptrs:
                ptrs.append(m.tgt)
    L = ["// the memory model (decision 0032 item 5, decision 0028 item 2): one value field and one flag field per cell type, the liveness cell",
         "field v_int: Int", "field d_int: Bool"]
    for T in ptrs:
        L += [f"field v_{pt(T)}: Ref", f"field d_{pt(T)}: Bool"]
    L += ["field tok: Bool", "field lv: Bool", ""]
    return "\n".join(L) + """
// cerastes:domain-ok 0028
domain Block {
  function loc(b: Block, i: Int): Ref
  function len(b: Block): Int
  function block_of(r: Ref): Block
  function offset_of(r: Ref): Int
  function member(r: Ref, k: Int): Block
  function parent_of(b: Block): Ref
  function index_of(b: Block): Int
  function lvloc(b: Block): Ref
  // cerastes:axiom-ok 0033
  axiom loc_inv { forall b: Block, i: Int :: { loc(b, i) } block_of(loc(b, i)) == b && offset_of(loc(b, i)) == i }
  // cerastes:axiom-ok 0034
  axiom loc_nonnull { forall b: Block, i: Int :: { loc(b, i) } loc(b, i) != null }
  // cerastes:axiom-ok 0035
  axiom member_inv { forall r: Ref, k: Int :: { member(r, k) } parent_of(member(r, k)) == r && index_of(member(r, k)) == k }
  // cerastes:axiom-ok 0036
  axiom member_lv { forall r: Ref, k: Int :: { lvloc(member(r, k)) } lvloc(member(r, k)) == lvloc(block_of(r)) }
}
"""


def indent(lines, n=1):
    pad = "  " * n
    return [pad + l for l in lines]


# ---------------------------------------------------------------- rows

def leaf_rows(a, S, g, lv_eq=True):
    """the rows of a hand-over of the whole block of `a` (a leaf with no nested units: a payload), each under `g ==>`"""
    def G(e):
        return f"assert {g} ==> ({e})"
    L = [G(wfp(a)), G(f"!((perm({TOK(a)}) != write) || (!{TOK(a)}))"), G(f"offset_of({a}) == 0"),
         G(f"lvloc(block_of({a})) == loc(block_of({a}), (-2))"), G(f"perm({LV(a)}) == write"), G(lens(a, S))]
    for k in range(len(S.mems)):
        L.append(G(f"!((perm({cv(a, S, k)}) != write) || (perm({cd(a, S, k)}) != write))"))
        L.append(G(cd(a, S, k)))
        L.append(G(f"{cd(a, S, k)} ==> {cellwf(a, S, k)}"))
    return L


def rows_block(a, S, g):
    """the block rows of a fold on demand over node `a` (the liveness row is checked after the fold)"""
    def G(e):
        return f"assert {g} ==> ({e})"
    L = [G(wfp(a)), G(f"!((perm({TOK(a)}) != write) || (!{TOK(a)}))"), G(f"offset_of({a}) == 0"),
         G(f"lvloc(block_of({a})) == loc(block_of({a}), (-2))"), G(lens(a, S))]
    for k in range(len(S.mems)):
        L.append(G(f"!((perm({cv(a, S, k)}) != write) || (perm({cd(a, S, k)}) != write))"))
        L.append(G(cd(a, S, k)))
        L.append(G(f"{cd(a, S, k)} ==> {cellwf(a, S, k)}"))
    return L


def fold_body(a, S, g, marks=None, null_folds=True, sibling=True, payload_rows=True, held_rows=True, psib=True):
    """the rows of one fold (on demand or written), under g, then the `fold` itself (item 8)"""
    marks = marks or {}
    body = rows_block(a, S, g)
    if "tok" in marks:
        body[1] += f" //@{marks['tok']}"
    for k in S.links():
        T = S.mems[k].tgt
        c = cv(a, S, k)
        if null_folds:
            body += [f"if (({a} != null) && (perm({cell(a, k)}.{vf(S, k)}) > none) && ({c} == null)) {{",
                     f"  fold acc({T.pred}(null), write)", "}"]
        if held_rows:
            body.append(f"assert {g} ==> (perm({T.pred}({c})) >= write)" + (f" //@{marks['held%d' % k]}" if 'held%d' % k in marks else ""))
        body.append(f"assert {g} ==> (({c} != null) ==> (perm({LV(c)}) == write))" + (f" //@{marks['live%d' % k]}" if 'live%d' % k in marks else ""))
    if sibling:
        ls = S.links()
        for i in range(len(ls)):
            for j in range(i + 1, len(ls)):
                if S.mems[ls[i]].tgt is S.mems[ls[j]].tgt:
                    row = f"assert {g} ==> (({cv(a, S, ls[i])} == null) || ({cv(a, S, ls[i])} != {cv(a, S, ls[j])}))"
                    mk = marks.get(f"sib{ls[i]}{ls[j]}")
                    body.append(row + (f" //@{mk}" if mk else ""))
    if payload_rows:
        for k in S.pays():
            R = S.mems[k].tgt
            r = cv(a, S, k)
            rows = leaf_rows(r, R, f"({r} != null)")
            # the rows are under `a != null` and under the payload's own guard
            for ri, row in enumerate(rows):
                body.append(row.replace(f"assert ({r} != null) ==>", f"assert {g} ==> (({r} != null) ==>", 1) + ")"
                            + (f" //@{marks['paytok%d' % k]}" if ri == 1 and f"paytok{k}" in marks else ""))
            if f"pay{k}" in marks:
                body[-1] += f" //@{marks['pay%d' % k]}"
        ps = S.pays() if psib else []
        for i in range(len(ps)):
            for j in range(i + 1, len(ps)):
                if S.mems[ps[i]].tgt is S.mems[ps[j]].tgt:
                    row = f"assert {g} ==> (({cv(a, S, ps[i])} == null) || ({cv(a, S, ps[i])} != {cv(a, S, ps[j])}))"
                    mk = marks.get(f"psib{ps[i]}{ps[j]}")
                    body.append(row + (f" //@{mk}" if mk else ""))
    body.append(f"fold acc({S.pred}({a}), write)" + (f" //@{marks['fold']}" if 'fold' in marks else ""))
    return body


def fod(a, S, label, second=False, marks=None, **kw):
    """fold on demand over `a` (0073 item 8); `second`: item 6, the instance's own empty instance first"""
    g = f"({a} != null)"
    L = [f"// permission/fold on demand ({label}): the rows below speak of the hand-over; the nested row is a plain held row"]
    if second:
        L += ["// item 6: the second instance of a predicate makes its own empty instance first (no row)",
              f"if ({a} == null) {{", f"  fold acc({S.pred}(null), write)", "}"]
    L.append(f"if (perm({S.pred}({a})) < write) {{")
    L += indent(fold_body(a, S, g, marks, **kw))
    L.append("}")
    L.append(f"assert perm({S.pred}({a})) >= write")
    L.append(f"assert {g} ==> (perm({LV(a)}) == write)")
    return L


def written_fold(a, S, label, marks=None, **kw):
    """a written `CERASTES_FOLD(cerastes_owns_block(a))`: the rows, then the fold, unconditionally"""
    g = f"({a} != null)"
    return [f"// written fold ({label}): the same rows, no guard on the instance held"] + fold_body(a, S, g, marks, **kw) + \
        [f"assert perm({S.pred}({a})) >= write", f"assert {g} ==> (perm({LV(a)}) == write)"]


def pair_row(a, b, mark=None):
    s = f"assert ({a} == null) || ({a} != {b})"
    if mark:
        s += f" //@{mark}"
    return ["// permission: two node instances are one (item 6: an empty instance holds nothing)", s]


def sep_row(a, q):
    return ["// permission: the instance shares a block with a site of this clause list",
            f"assert ({a} != null) ==> (block_of({a}) != block_of({q}))"]


def unfold_ins(a, S):
    k = S.links()[0]
    return ["// inserted unfold (cell-tested guard on the node's first link; no row; unfold.failed stays internal)",
            f"if ((({a} != null) && (perm({cv(a, S, k)}) == none)) && (perm({S.pred}({a})) >= write)) {{",
            f"  unfold acc({S.pred}({a}), write)", "}"]


def free_rows(a, S, mark=None):
    g = f"(!({a} == null))"

    def G(e):
        return f"assert {g} ==> ({e})"
    L = [f"assert {wfs(a, S)}", G(wfp(a)), G(f"!((perm({TOK(a)}) != write) || (!{TOK(a)}))"),
         G(f"offset_of({a}) == 0"), G(f"lvloc(block_of({a})) == loc(block_of({a}), (-2))"),
         G(f"perm({LV(a)}) == write"), G(lens(a, S))]
    for k in range(len(S.mems)):
        L.append(G(f"!((perm({cv(a, S, k)}) != write) || (perm({cd(a, S, k)}) != write))"))
        L.append(G(f"{cd(a, S, k)} ==> {cellwf(a, S, k)}"))
    if mark:
        L[2] += f" //@{mark}"
    return L


def site_rows(a, S):
    L = [f"assert {a} != null", f"assert {wfp(a)}", f"assert !((perm({TOK(a)}) != write) || (!{TOK(a)}))",
         f"assert offset_of({a}) == 0", f"assert lvloc(block_of({a})) == loc(block_of({a}), (-2))",
         f"assert perm({LV(a)}) == write", f"assert {lens(a, S)}"]
    for k in range(len(S.mems)):
        L.append(f"assert !((perm({cv(a, S, k)}) != write) || (perm({cd(a, S, k)}) != write))")
        L.append(f"assert {cd(a, S, k)} ==> {cellwf(a, S, k)}")
    L += [f"assert {cd(a, S, k)}" for k in range(len(S.mems))]
    return L


def site_contract(p, S):
    """a block site over a node-holding structure (links only): wf, the atom with the links' d, the units"""
    return [wfs(p, S), block_atom(p, S, True, "all")] + [unit(cv(p, S, k), S.mems[k].tgt) for k in S.links()]


def site_hand_over(a, S, label, marks=None, force_second=False):
    """a hand-over of the site over `a`: the site's rows, a separation row per link, the units' fold on demand (the
    second of one predicate with its null fold), the pair rows"""
    L = site_rows(a, S)
    ls = S.links()
    for k in ls:
        L += sep_row(cv(a, S, k), a)
    seen = []
    for k in ls:
        T = S.mems[k].tgt
        second = (T in seen) or force_second
        L += fod(cv(a, S, k), T, label, second=second)
        for k2 in ls:
            if k2 < k and S.mems[k2].tgt is T:
                L += pair_row(cv(a, S, k2), cv(a, S, k))
        seen.append(T)
    return L


def leak_rows(preds, exempt):
    """end row: exempt maps predicate -> list of exempt expressions"""
    L = ["assert forperm t: Ref [t.tok] :: false"]
    for P in preds:
        ex = " || ".join(f"(x == {e})" for e in exempt.get(P.name, [])) or "false"
        L.append(f"assert forperm x: Ref [{P.pred}(x)] :: (x == null) || {ex}")
    return L


# ---------------------------------------------------------------- a method builder

class M:
    def __init__(self, uni, name, params, rets=None, reqs=(), enss=(), dec="", comment="", structs=""):
        self.u = uni
        self.name, self.params, self.rets = name, params, rets or []
        self.reqs, self.enss, self.dec = list(reqs), list(enss), dec
        self.comment, self.structs = comment, structs
        self.vars = []
        self.b = []
        self.nt = 0

    def tmp(self, typ="Ref"):
        n = f"t__{self.nt}"
        self.nt += 1
        self.vars.append((n, typ))
        return n

    def var(self, n, typ="Ref"):
        if (n, typ) not in self.vars:
            self.vars.append((n, typ))
        return n

    def add(self, *ls):
        for l in ls:
            if isinstance(l, (list, tuple)):
                self.add(*l)
            elif "\n" in l:
                self.b.extend(l.split("\n"))
            else:
                self.b.append(l)

    cmode = False
    mkn = 0

    def mk(self, label, cases=()):
        """(c) feasibility marker: `assert false` in a branch on a fresh Bool; `cases`: pointer expressions, each marked null and not"""
        if not self.cmode:
            return
        def one(tag, cond=None):
            M.mkn += 1
            n = f"fz__{M.mkn}"
            self.var(n, "Bool")
            c = n if cond is None else f"{n} && {cond}"
            self.add(f"if ({c}) {{", f"  assert false //@{self.name}_{label}{tag}", "}")
        one("")
        for i, e in enumerate(cases):
            if isinstance(e, tuple):
                if len(e) == 2:
                    one(f"_c{i}null", f"{e[0]} == null")
                    one(f"_c{i}nn_CTL", f"{e[0]} != null")
                else:
                    one(f"_c{i}null_CTL", f"{e[0]} == null")
                    one(f"_c{i}nn", f"{e[0]} != null")
                continue
            one(f"_c{i}null", f"{e} == null")
            one(f"_c{i}nn", f"{e} != null")

    def copy_ptr(self, dst, src):
        self.add(f"assert ({src} != null) ==> (perm({LV(src)}) > none)", f"{dst} := {src}")

    def load_ptr(self, dst, a, S, k):
        t = self.tmp()
        self.add(f"assert {a} != null", f"assert perm({cv(a, S, k)}) > none", f"assert {cd(a, S, k)}", f"{t} := {cv(a, S, k)}")
        self.copy_ptr(dst, t)

    def load_int(self, dst, a, S, k):
        self.add(f"assert {a} != null", f"assert perm({cv(a, S, k)}) > none", f"assert {cd(a, S, k)}", f"{dst} := {cv(a, S, k)}")

    def store_ptr(self, a, S, k, val, mark=None):
        m = S.mems[k]
        t = self.tmp()
        self.add(f"assert {a} != null", f"{t} := {cell(a, k)}",
                 f"assert !((perm({t}.{vf(S, k)}) != write) || (perm({t}.{df(S, k)}) != write))",
                 "// permission: owning field receives a pointer that is neither the start of a block the function holds nor an instance it holds")
        tokd = f"((offset_of({val}) == 0) && (perm({TOK(val)}) == write))"
        if m.kind == "link":
            ok = f"({tokd} || (perm({m.tgt.pred}({val})) >= write))"
        else:
            ok = tokd
        self.add(f"if (!(({val} != null) ==> {ok})) {{", "  assert false" + (f" //@{mark}" if mark else ""), "}")
        self.add(f"{t}.{vf(S, k)} := {val}", f"{t}.{df(S, k)} := true")

    def store_int(self, a, S, k, val):
        t = self.tmp()
        self.add(f"assert {a} != null", f"{t} := {cell(a, k)}",
                 f"assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))",
                 f"{t}.v_int := {val}", f"{t}.d_int := true")

    def malloc(self, v, S):
        t = self.tmp()
        self.add(f"{t} := f_malloc_{S.name}()", f"assert ({t} != null) ==> (perm({LV(t)}) > none)", f"{v} := {t}",
                 f"assert ({v} != null) ==> (perm({LV(v)}) > none)",
                 f"if ((({v} == null) ? 1 : 0) != 0) {{", "  f_abort()", "}", f"assert {v} != null")

    def free(self, v, S, mark=None):
        self.add(free_rows(v, S, mark=mark), f"f_free_{S.name}({v})")

    def call_unit(self, callee, args, a, S, label="call", dst=None, mark=None, marks=None, second=False):
        self.add(fod(a, S, label, second=second, marks=marks))
        call = f"{callee}({', '.join(args)})"
        if dst:
            call = f"{dst} := {call}"
        self.add(call + (f" //@{mark}" if mark else ""))

    def sub(self, header, fn, footer="}"):
        saved = self.b
        self.b = []
        fn()
        inner = self.b
        self.b = saved
        self.add(header, indent(inner), footer)

    def ifelse(self, cond, f1, f2=None):
        self.sub(f"if ({cond}) {{", f1, "}" if f2 is None else "} else {")
        if f2 is not None:
            saved = self.b
            self.b = []
            f2()
            inner = self.b
            self.b = saved
            self.add(indent(inner), "}")

    def render(self):
        L = []
        if self.comment:
            L.append(f"// {self.comment}")
        sig = f"method {self.name}({', '.join(f'{p}: {t}' for p, t in self.params)})"
        if self.rets:
            sig += f" returns ({', '.join(f'{p}: {t}' for p, t in self.rets)})"
        if self.structs:
            sig += f" // cerastes:struct-types {self.structs}"
        L.append(sig)
        for r in self.reqs:
            L.append(f"  requires {r}")
        for e in self.enss:
            L.append(f"  ensures {e}")
        L.append(f"  decreases{(' ' + self.dec) if self.dec else ''}")
        L.append("{")
        for n, t in self.vars:
            L.append(f"  var {n}: {t}")
        L += indent(self.b)
        L.append("}")
        return L + [""]


def trusted(uni, names):
    """malloc, free per structure; abort once"""
    L = ["// C/C++ function `abort`", "// cerastes:trusted-contract vlibc: abort never returns (C23 7.24.4.1)",
         "method f_abort()", "  ensures false", "  decreases _", ""]
    for n in names:
        S = uni[n]
        L += [f"// C/C++ function `malloc` (struct {n})",
              f"// cerastes:trusted-contract vlibc: malloc returns NULL or the start of a new allocation of size bytes, its contents indeterminate (C23 7.24.3.6); typed view: one struct {n}, decision 0047",
              f"method f_malloc_{n}() returns (res: Ref) // cerastes:struct-types res={S.tag}",
              f"  ensures {wfs('res', S)}",
              f"  ensures (!(res == null)) ==> ({block_atom('res', S, True, 'none')})",
              "  decreases _", "",
              f"// C/C++ function `free` (struct {n})",
              f"// cerastes:trusted-contract vlibc: free ends the allocation ptr is the start of; free(NULL) does nothing (C23 7.24.3.3); typed view: one struct {n}, decision 0047",
              f"method f_free_{n}(p_ptr__0: Ref) // cerastes:struct-types p_ptr__0={S.tag}",
              f"  requires {wfs('p_ptr__0', S)}",
              f"  requires (!(p_ptr__0 == null)) ==> ({block_atom('p_ptr__0', S, True, 'none')})",
              "  decreases _", ""]
    return "\n".join(L) + "\n"


class Fixture:
    def __init__(self, uni, fname, desc, expects=(), preds=None, note=""):
        self.u, self.fname, self.desc, self.expects = uni, fname, desc, (expects if isinstance(expects, str) else list(expects))
        self.sections = []
        for S in (preds if preds is not None else [S for S in uni.list if S.links()]):
            self.sections.append(predicate_decl(S))

    def add(self, lines):
        if isinstance(lines, str):
            self.sections.append(lines)
        else:
            self.sections.append("\n".join(lines) + "\n")

    def write(self):
        if self.expects == "ALL":
            self.expects = "PRE"
            marks = self.write()
            self.expects = [(mk, "assert:assertion.false") for mk in marks if not mk.startswith("#")]
            return self.write()
        n_exp = max(1, len(self.expects)) if self.expects != "PRE" else 1
        desc = [f"// {d}" for d in self.desc]
        common = ["// S59 hand-written fixture (second group) of record 0073's target shapes (plan .claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md section 2 items 2 to 14), in the emitted style of record 0071 (tests/viper-smoke/memory/s58_*.vpr): node predicates, units, the guarded inserted unfold, the fold on demand with its rows, the leak rows.",
                  "// (hand-written spike fixture, generated by build/m4.5f5/s1/s59/gen_*.py with lib2.py, not emitted by the tool and not checked by lint_viper.py; no `define`: every row is expanded as lowering will write it; no inhale or assume; no wf methods)"]
        header_len = n_exp + len(desc) + len(common)
        body = fields_header(self.u) + "\n" + "\n".join(self.sections)
        marks = {}
        out_lines = []
        bl = body.split("\n")
        for i, l in enumerate(bl):
            m = re.search(r" //@(\w+)\s*$", l)
            if m:
                marks[m.group(1)] = header_len + i + 1
                l = l[:m.start()]
                if self.expects in ("PRE",) and ("assert false" not in l or "CTL" in m.group(1)):
                    marks.pop(m.group(1))
                    marks["#" + m.group(1)] = header_len + i + 1
            out_lines.append(l)
        if self.expects == "PRE":
            self.expects = []
            self.pre = True
        if self.expects:
            ex = [f"// expect: error {cat} @ L{marks[mk]}" for mk, cat in self.expects]
        else:
            ex = ["// expect: verified"]
        with open(os.path.join(OUT, self.fname), "w") as f:
            f.write("\n".join(ex + desc + common + out_lines))
        return marks
