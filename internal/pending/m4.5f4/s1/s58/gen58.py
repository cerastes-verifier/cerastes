#!/usr/bin/env python3
"""S58 generator: hand-written Viper in the emitted style of record 0071 (plan .claude/plans/m4-5f4-recursive-owning-fields.md section 2, items 2 to 12).
Statement lines the encoder already writes are taken from base57.py (S57's generator, itself from the encoder's own output); what record 0071 adds is written here.
Usage: gen58.py  (writes out/*.vpr)"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import base57 as B
from base57 import (shape, shape0, lens, block, leaf, L, ptr_range, int_range, chain, ptr_use, live_use, read_ptr, read_int, free_rows, fold_block_rows, indent,
                     method, HEAD, assemble, find_line, after, unit, VP, DP, MIN, MAX)

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "out")
PL = "PL_node__0"
F_CREATE, F_PUSH, F_POP, F_NDISPOSE, F_DISPOSE, F_MAIN = ("f_create_stack__1", "f_stack_push__2", "f_stack_pop__3", "f_nodes_dispose__4", "f_stack_dispose__5", "f_main__6")
F_MALLOC_S, F_MALLOC_N, F_ABORT, F_FREE_N, F_FREE_S = "f_malloc__7", "f_malloc__8", "f_abort__9", "f_free__10", "f_free__11"
B.F_MALLOC_S, B.F_MALLOC_N, B.F_ABORT, B.F_FREE_N, B.F_FREE_S = F_MALLOC_S, F_MALLOC_N, F_ABORT, F_FREE_N, F_FREE_S

NO_BACK_FOLD = False
FEAS = False  # (c): `if (nd_k && cond) { assert false }` markers after every contract and invariant
_nd = []
_marks = []


def feas(name, *conds):
    """feasibility markers: one per condition; an unconstrained Bool keeps the path alive, so one run checks every marker"""
    if not FEAS:
        return []
    o = []
    for i, (c, err) in enumerate(conds):
        v = f"nd_{len(_nd)}"
        _nd.append(v)
        mark = f"// feasibility marker {name}: {i}"
        _marks.append((mark, err))
        o += [mark, f"if ({v} && ({c})) {{", "  assert false", "}"]
    return o


def nd_decls(since):
    return [f"{v}: Bool" for v in _nd[since:]]


PROBE = False  # (d): a repeated guarded unfold becomes `assert false`: its then-branch must be infeasible
GUARD = "cell"  # the unfold guard: "cell" (the cell-tested one) or "plain"


def write(name, lines):
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, name), "w") as f:
        f.write("\n".join(lines) + "\n")


def header(expect, what, extra=()):
    o = [f"// expect: {e}" for e in expect]
    o.append(f"// {what}")
    o.append("// S58 hand-written fixture of record 0071's target shapes (plan .claude/plans/m4-5f4-recursive-owning-fields.md section 2 items 2 to 12), in the style of the S57 fixtures "
             "(tests/viper-smoke/memory/s57_*.vpr: the encoder's own lines) plus hand-written 0071 additions: the list predicate, the unit over a loaded leaf, the guarded inserted unfold, the folds on demand, the separation rows, the value rule's second disjunct, the leak rows with the null exemption, `decreases P(n)`.")
    o.append("// (hand-written spike fixture, not emitted by the tool and not checked by lint_viper.py; no `define`: every row is expanded as lowering will write it; no inhale or assume)")
    o += list(extra)
    o.append("// the memory model (decision 0032 item 5, decision 0028 item 2): one value field and one flag field per cell type, the liveness cell")
    return o


def asm(expect, what, parts, extra=()):
    lines = header(expect, what, extra) + HEAD.rstrip("\n").split("\n") + [""]
    for p in parts:
        lines += p
    while lines and lines[-1] == "":
        lines.pop()
    return lines


def finalize(name, expect_specs, what, parts, extra=()):
    """expect_specs: [(category, needle-or-locator, nth)] -> `// expect: error <category> @ L<n>`; [] -> verified; None -> no expectation line check (recorded)"""
    ph = ["verified"] if not expect_specs else [f"error {c} @ L0" for c, n, k in expect_specs]
    lines = asm(ph, what, parts, extra)
    if expect_specs:
        ex = [f"error {c} @ L{n(lines) if callable(n) else find_line(lines, n, k)}" for c, n, k in expect_specs]
        lines = asm(ex, what, parts, extra)
        for (c, n, k), e in zip(expect_specs, ex):
            assert f"@ L{n(lines) if callable(n) else find_line(lines, n, k)}" in e, (name, n)
    write(name, lines)
    return lines


# ---------------------------------------------------------------------------------------------------------------------
# the list predicate (item 2): one parameter, the node's block atom (no liveness cell), the nested unit over the owning member, nullable, no value clause
def list_unit(x):
    return unit(PL, x, True)


def predicate_list():
    nb = block("p", "node", lv=False)
    nested = f"acc({PL}({leaf('p')}), write) && (({leaf('p')} != null) ==> acc(lvloc(block_of({leaf('p')})).lv, write))"
    return ["// C/C++ predicate `struct node` (the list its `next` owns: cerastes's own list predicate, record 0071 item 2; nullable, one nested instance, no value clause)",
            f"predicate {PL}(p: Ref) {{", f"  (p != null) ==> (({chain(nb)}) && ({nested}))", "}", ""]


# ---------------------------------------------------------------------------------------------------------------------
# rows
def fold_list_rows(x, skip_nested_held=False):
    """the rows of `fold PL(x)` (0070 item 6, no value clause): every row under x != null ==>, the nested row a plain held row"""
    g = f"({x} != null) ==> "
    o = [f"assert {shape(x, 'node')}"]
    o += fold_block_rows(x, "node", g)
    nl = leaf(x)
    if not skip_nested_held:
        o.append(f"assert {g}(perm({PL}({nl})) >= write)")
    o.append(f"assert {g}(({nl} != null) ==> (perm(lvloc(block_of({nl})).lv) == write))")
    return o


def fold_on_demand(a, msg="hand-over"):
    """item 8: `if (perm(P(a)) < write) { <the rows of the fold> ; fold acc(P(a), write) }`, one node deep"""
    o = [f"// permission/fold on demand ({msg}): the rows below speak of the hand-over; the nested row is a plain held row",
         f"if (perm({PL}({a})) < write) {{"]
    o += indent(fold_list_rows(a))
    o += [f"  fold acc({PL}({a}), write)", "}"]
    return o


def held_rows(a):
    """held; the guarded liveness (item 4's rows after the fold on demand)"""
    return [f"assert perm({PL}({a})) >= write", f"assert ({a} != null) ==> (perm(lvloc(block_of({a})).lv) == write)"]


def sep_rows(a, sites):
    """the separation row per list instance against every block site of its clause list (item 4)"""
    return [f"// permission: the list {a} owns shares a block with a site of this clause list", ] + [f"assert ({a} != null) ==> (block_of({a}) != block_of({s}))" for s in sites]


def list_rows(a, sites, demand=True, msg="hand-over"):
    o = []
    if demand:
        o += fold_on_demand(a, msg)
    o += held_rows(a)
    o += sep_rows(a, sites)
    return o


def site_rows(x, T="stack"):
    """the rows of a block site at a call / a return (from the encoder's output for stack_push: tmpl/ports.vpr)"""
    o = [f"assert {x} != null", f"assert {shape0(x)}", f"assert !((perm(loc(block_of({x}), (-1)).tok) != write) || (!loc(block_of({x}), (-1)).tok))", f"assert offset_of({x}) == 0",
         f"assert lvloc(block_of({x})) == loc(block_of({x}), (-2))", f"assert perm(lvloc(block_of({x})).lv) == write", f"assert (len(block_of({x})) == 1) && {lens(x, T)}"]
    for kind, k in B.members(T):
        if kind == "ptr":
            o += [f"assert !((perm({L(x, k)}.{VP}) != write) || (perm({L(x, k)}.{DP}) != write))", f"assert {L(x, k)}.{DP}", f"assert {L(x, k)}.{DP} ==> {ptr_range(f'{L(x, k)}.{VP}')}"]
        else:
            o += [f"assert !((perm({L(x, k)}.v_int) != write) || (perm({L(x, k)}.d_int) != write))", f"assert {L(x, k)}.d_int", f"assert {L(x, k)}.d_int ==> {int_range(f'{L(x, k)}.v_int')}"]
    return o


def site_line(x, T="stack"):
    return chain(block(x, T, lv=True, flags=True))


def guarded_unfold(v, first=True):
    """item 6: the inserted unfold, guarded (S58 (d) picks the guard)"""
    cell = f"{L(v, 0)}.{VP}"
    g = f"(({v} != null) && (perm({cell}) == none)) && (perm({PL}({v})) >= write)" if GUARD == "cell" else f"({v} != null) && (perm({PL}({v})) >= write)"
    body = ["  unfold acc(" + f"{PL}({v}), write)"] if (first or not PROBE) else ["  assert false"]
    return [f"// inserted unfold ({'cell-tested' if GUARD == 'cell' else 'plain'} guard; no row; unfold.failed stays internal)", f"if ({g}) {{"] + body + ["}"]


def written_unfold(v):
    return [f"assert perm({PL}({v})) >= write", f"unfold acc({PL}({v}), write)"]


def written_fold(v):
    """CERASTES_FOLD(cerastes_owns_block(v)): 0070's statement over the list instance, with its rows (item 9)"""
    return fold_list_rows(v) + [f"fold acc({PL}({v}), write)"]


def back_rows(v, exempt_extra="false"):
    """the rows at a back edge: fold on demand, held, guarded liveness; then the token row and the list leak row (item 12: `x == null || E`, no `<= write` row)"""
    o = (fold_on_demand(v, "back edge") if not NO_BACK_FOLD else []) + held_rows(v)
    o += ["assert forperm t: Ref [t.tok] :: false", f"assert forperm x: Ref [{PL}(x)] :: (x == null) || (x == {v})"]
    return o


def end_rows(tok_ex, list_ex):
    return ["goto l_end", "assert false", "label l_end", f"assert forperm t: Ref [t.tok] :: {tok_ex}", f"assert forperm x: Ref [{PL}(x)] :: (x == null) || {list_ex}"]


# ---------------------------------------------------------------------------------------------------------------------
# the prelude of (a): malloc, abort, free for node and stack (as S57)
def prelude():
    return B.prelude()


# ---------------------------------------------------------------------------------------------------------------------
# (m) the dispose loop
def loop_head(n="v_n__0"):
    return [f"  invariant {shape0(n)}", f"  invariant {list_unit(n)}", f"  decreases {PL}({n})"]


def dispose_body(variant="base", n="v_n__0", nx="v_next__1"):
    """nodes_dispose's body: variants base | entry_open | backedge_open | never_opens | leaves_n | refold_next"""
    body = [f"{n} := p_n__0"] + feas("nodes_dispose requires", ("p_n__0 == null", True), ("p_n__0 != null", True))
    if variant == "entry_open":
        body += [live_use(n), f"if (((({n} != null) ? 1 : 0)) != 0) {{"]
        body += indent(guarded_unfold(n) + read_int("t__2", n, 1))
        body += ["}"]
    body += fold_on_demand(n, "loop entry") + held_rows(n)
    loop = ["while (true)"] + loop_head(n) + ["{"]
    lb = feas("nodes_dispose invariant", (f"{n} == null", True), (f"{n} != null", True)) + [live_use(n), f"if (!((({n} != null) ? 1 : 0) != 0)) {{", "  goto l_brk__1", "}"]
    if variant == "never_opens":
        # the body reads nothing of the list and leaves n
        pass
    elif variant == "leaves_n":
        lb += guarded_unfold(n) + read_ptr("t__0", n, 0) + [live_use("t__0"), f"{nx} := t__0"]
        # n stays: the list is open at the back edge, the fold on demand closes it
    else:
        lb += guarded_unfold(n) + read_ptr("t__0", n, 0) + [live_use("t__0"), f"{nx} := t__0"]
        lb += guarded_unfold(n, first=False) + free_rows(n, "node", F_FREE_N)
        lb += [live_use(nx), f"{n} := {nx}"]
        if variant == "backedge_open":
            lb += [live_use(n), f"if (((({n} != null) ? 1 : 0)) != 0) {{"]
            lb += indent(guarded_unfold(n) + read_int("t__2", n, 1))
            lb += ["}"]
    lb += back_rows(n)
    loop += indent(lb) + ["}", "label l_brk__1"] + feas("nodes_dispose after the loop", (f"{n} == null", True))
    body += loop
    body += end_rows("false", "false")
    return body


def nodes_dispose(variant="base"):
    n = "v_n__0"
    since = len(_nd)
    body = dispose_body(variant)
    decl = [f"{n}: Ref", "v_next__1: Ref", "t__0: Ref"] + (["t__2: Int"] if variant in ("entry_open", "backedge_open") else []) + nd_decls(since)
    return method(F_NDISPOSE, "p_n__0: Ref", None, "p_n__0=struct_0_node", [shape("p_n__0", "node"), list_unit("p_n__0")], [], body, decl, "nodes_dispose")


def wf_ndispose():
    return ["// well-formedness of the contract of C/C++ function `nodes_dispose`", f"method {F_NDISPOSE}__wf(p_n__0: Ref) // cerastes:struct-types p_n__0=struct_0_node",
            f"  requires {shape('p_n__0', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]


def prelude_node():
    """malloc/abort/free of struct node only"""
    o = ["// C/C++ function `free`",
         "// cerastes:trusted-contract vlibc: free ends the allocation ptr is the start of; free(NULL) does nothing (C23 7.24.3.3); typed view: one struct node (16 bytes), decision 0047",
         f"method {F_FREE_N}(p_ptr__0: Ref) // cerastes:struct-types p_ptr__0=struct_0_node",
         f"  requires {shape('p_ptr__0', 'node')}",
         f"  requires (!(p_ptr__0 == null)) ==> ({chain(block('p_ptr__0', 'node', lv=True, flags=False))})",
         "  decreases _", "",
         "// well-formedness of the contract of C/C++ function `free`", f"method {F_FREE_N}__wf(p_ptr__0: Ref) // cerastes:struct-types p_ptr__0=struct_0_node",
         f"  requires {shape('p_ptr__0', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    return o


def parts_m(variant="base"):
    return [predicate_list(), nodes_dispose(variant), prelude_node(), wf_ndispose()]




# ---------------------------------------------------------------------------------------------------------------------
# (a) the consumer whole (port.md)
def cellv(x, k=0):
    return f"{L(x, k)}.{VP}"


def exm_assign(var, x):
    """the leaf's value at the return, read where its site's rows have passed (a guarded read, so a lost cell is not a second error)"""
    c = cellv(x)
    return f"{var} := (perm({c}) > none) ? {c} : null"


def abort_if_null(v):
    return B.abort_if_null(v)


def create_stack(twin=None):
    s = "v_s__0"
    body = ["t__0 := " + F_MALLOC_S + "()", live_use("t__0"), f"{s} := t__0", live_use(s)] + abort_if_null(s)
    body += [f"assert {s} != null", f"t__1 := {L(s, 0)}", f"assert !((perm(t__1.{VP}) != write) || (perm(t__1.{DP}) != write))", f"t__1.{VP} := null", f"t__1.{DP} := true"]
    body += [live_use(s), f"res := {s}", f"assert {shape('res', 'stack')}"]
    body += site_rows("res") + list_rows(cellv("res"), ["res"], msg="return") + [exm_assign("exm_L0__0", "res"), f"assert true && ({cellv('res')} == null)"]
    body += end_rows("(offset_of(res) == 0) && (t == loc(block_of(res), (-1)))", "(x == exm_L0__0)")
    return method(F_CREATE, "", "res: Ref", "res=struct_1_stack", [], [shape("res", "stack"), site_line("res"), list_unit(cellv("res")), f"true && ({cellv('res')} == null)"], body,
                  [f"{s}: Ref", "t__0: Ref", "t__1: Ref", "exm_L0__0: Ref"], "create_stack")


def stack_contract(s):
    return [shape(s, "stack"), site_line(s), list_unit(cellv(s))]


def value_rule(t):
    """item 7: a list leaf's value rule: the start of a block the function holds, or a list it holds"""
    return [f"// permission: owning field receives a pointer that is neither the start of a block the function holds nor a list it holds",
            f"if (!(({t} != null) ==> (((offset_of({t}) == 0) && (perm(loc(block_of({t}), (-1)).tok) == write)) || (perm({PL}({t})) >= write)))) {{", "  assert false", "}"]


def push(twin=None):
    s, v, n = "v_s__0", "v_value__1", "v_n__2"
    since = len(_nd)
    body = [f"{s} := p_s__0", f"{v} := p_value__1"] + feas("stack_push requires", (f"{cellv('p_s__0')} == null", True), (f"{cellv('p_s__0')} != null", True), (f"({cellv('p_s__0')} != null) && (block_of({cellv('p_s__0')}) == block_of(p_s__0))", False))
    body += ["t__0 := " + F_MALLOC_N + "()", live_use("t__0"), f"{n} := t__0", live_use(n)] + abort_if_null(n)
    body += [f"assert {n} != null"]
    if twin == "neither":
        body += [f"assert (offset_of({n}) + 1) <= len(block_of({n}))", f"t__1 := loc(block_of({n}), offset_of({n}) + 1)"]
    else:
        body += read_ptr("t__1", s, 0)
    body += [ptr_use("t__1", "node"), f"t__2 := {L(n, 0)}", f"assert !((perm(t__2.{VP}) != write) || (perm(t__2.{DP}) != write))"] + value_rule("t__1")
    body += [f"t__2.{VP} := t__1", f"t__2.{DP} := true", f"assert {n} != null", f"t__3 := {L(n, 1)}",
             "assert !((perm(t__3.v_int) != write) || (perm(t__3.d_int) != write))", f"t__3.v_int := {v}", "t__3.d_int := true",
             f"assert {s} != null", ptr_use(n, "node"), f"t__4 := {L(s, 0)}", f"assert !((perm(t__4.{VP}) != write) || (perm(t__4.{DP}) != write))"] + value_rule(n)
    body += [f"t__4.{VP} := {n}", f"t__4.{DP} := true"]
    body += site_rows("p_s__0") + list_rows(cellv("p_s__0"), ["p_s__0"], msg="return") + [exm_assign("exm_L0__0", "p_s__0"), f"assert true && ({cellv('p_s__0')} != null)"]
    body += end_rows("(offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))", "(x == exm_L0__0)")
    req = [int_range("p_value__1")] + stack_contract("p_s__0")
    ens = [site_line("p_s__0"), list_unit(cellv("p_s__0")), f"true && ({cellv('p_s__0')} != null)"]
    return method(F_PUSH, "p_s__0: Ref, p_value__1: Int", None, "p_s__0=struct_1_stack", req, ens, body,
                  [f"{s}: Ref", f"{v}: Int", f"{n}: Ref"] + [f"t__{i}: Ref" for i in range(5)] + ["exm_L0__0: Ref"] + nd_decls(since), "stack_push")


def pop(twin=None):
    s, hd, r = "v_s__0", "v_head__1", "v_result__2"
    since = len(_nd)
    body = [f"{s} := p_s__0"] + feas("stack_pop requires", (f"{cellv('p_s__0')} != null", True), (f"{cellv('p_s__0')} == null", False)) + read_ptr("t__0", s, 0) + [live_use("t__0"), f"{hd} := t__0"]
    body += guarded_unfold(hd) + read_int(r, hd, 1)
    body += [f"assert {s} != null"] + guarded_unfold(hd, first=False)
    if twin == "drops_rest":
        body += [f"t__1 := null"]
    else:
        body += read_ptr("t__1", hd, 0) + [ptr_use("t__1", "node")]
    body += [f"t__2 := {L(s, 0)}", f"assert !((perm(t__2.{VP}) != write) || (perm(t__2.{DP}) != write))"]
    if twin != "drops_rest":
        body += value_rule("t__1")
    body += [f"t__2.{VP} := t__1", f"t__2.{DP} := true"]
    body += guarded_unfold(hd, first=False) + free_rows(hd, "node", F_FREE_N)
    body += ["res := " + r]
    body += site_rows("p_s__0") + list_rows(cellv("p_s__0"), ["p_s__0"], msg="return") + [exm_assign("exm_L0__0", "p_s__0")]
    body += end_rows("(offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))", "(x == exm_L0__0)")
    req = stack_contract("p_s__0") + [f"true && ({cellv('p_s__0')} != null)"]
    ens = [int_range("res"), site_line("p_s__0"), list_unit(cellv("p_s__0"))]
    return method(F_POP, "p_s__0: Ref", "res: Int", "p_s__0=struct_1_stack", req, ens, body,
                  [f"{s}: Ref", f"{hd}: Ref", f"{r}: Int", "t__0: Ref", "t__1: Ref", "t__2: Ref", "exm_L0__0: Ref"] + nd_decls(since), "stack_pop")


def stack_dispose(twin=None):
    s, n, nx = "v_s__0", "v_n__1", "v_next__2"
    since = len(_nd)
    body = [f"{s} := p_s__0"] + feas("stack_dispose requires", (f"{cellv('p_s__0')} == null", True), (f"{cellv('p_s__0')} != null", True))
    if twin != "free_only":
        body += read_ptr("t__0", s, 0) + [live_use("t__0"), f"{n} := t__0"]
        body += fold_on_demand(n, "loop entry") + held_rows(n)
        loop = ["while (true)"] + loop_head(n) + ["{"]
        lb = feas("stack_dispose invariant", (f"{n} == null", True), (f"{n} != null", True)) + [live_use(n), f"if (!((({n} != null) ? 1 : 0) != 0)) {{", "  goto l_brk__1", "}"]
        lb += guarded_unfold(n) + read_ptr("t__1", n, 0) + [live_use("t__1"), f"{nx} := t__1"]
        lb += guarded_unfold(n, first=False) + free_rows(n, "node", F_FREE_N)
        lb += [live_use(nx), f"{n} := {nx}"] + back_rows(n)
        body += loop + indent(lb) + ["}", "label l_brk__1"] + feas("stack_dispose after the loop", ("true", True))
    body += free_rows(s, "stack", F_FREE_S)
    body += end_rows("false", "false")
    return method(F_DISPOSE, "p_s__0: Ref", None, "p_s__0=struct_1_stack", stack_contract("p_s__0"), [], body,
                  [f"{s}: Ref", f"{n}: Ref", f"{nx}: Ref", "t__0: Ref", "t__1: Ref"] + nd_decls(since), "stack_dispose")


def stack_call(fn, s, lhs=None, args=None, pure=None, uses_list=True):
    """a call of a function whose contract holds the site over s and the list instance over s->head (item 4's rows, after the site's rows)"""
    o = [f"assert {shape(s, 'stack')}"] + site_rows(s) + list_rows(cellv(s), [s], msg="call") + [live_use(s)]
    o += ([f"assert true && ({cellv(s)} != null)"] if pure else [])
    a = args if args is not None else s
    o.append(f"{lhs + ' := ' if lhs else ''}{fn}({a})")
    return o


def main_prog(twin=None):
    s = "v_s__0"
    since = len(_nd)
    c = cellv(s)
    body = [f"t__0 := {F_CREATE}()", live_use("t__0"), f"{s} := t__0"] + feas("create_stack ensures", (f"{c} == null", True), (f"{c} != null", False))
    body += stack_call(F_PUSH, s, args=f"{s}, 10") + feas("stack_push ensures", (f"{c} != null", True), (f"{c} == null", False))
    body += stack_call(F_PUSH, s, args=f"{s}, 20") + feas("stack_push ensures (2)", (f"{c} != null", True))
    body += stack_call(F_POP, s, lhs="t__1", pure=True) + feas("stack_pop ensures", (f"{c} == null", True), (f"{c} != null", True))
    body += stack_call(F_DISPOSE, s) + feas("stack_dispose", ("true", True))
    if twin == "use_after_dispose":
        body += stack_call(F_POP, s, lhs="t__2", pure=True)
    body += ["res := 0"] + end_rows("false", "false")
    return method(F_MAIN, "", "res: Int", "", [], [int_range("res")], body, [f"{s}: Ref", "t__0: Ref", "t__1: Int", "t__2: Int"] + nd_decls(since), "main")


def wf_all():
    o = []
    o += ["// well-formedness of the contract of C/C++ function `create_stack`", f"method {F_CREATE}__wf(res: Ref, hv_r_m0_post: Ref) // cerastes:struct-types res=struct_1_stack",
          f"  requires {shape('res', 'stack')}", f"  requires {shape('hv_r_m0_post', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    o += ["// well-formedness of the contract of C/C++ function `stack_push`", f"method {F_PUSH}__wf(p_s__0: Ref, p_value__1: Int, hv_0_m0_post: Ref) // cerastes:struct-types p_s__0=struct_1_stack",
          f"  requires {shape('p_s__0', 'stack')}", f"  requires {int_range('p_value__1')}", f"  requires {shape('hv_0_m0_post', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    o += ["// well-formedness of the contract of C/C++ function `stack_pop`", f"method {F_POP}__wf(p_s__0: Ref, res: Int, hv_0_m0_pre: Ref) // cerastes:struct-types p_s__0=struct_1_stack",
          f"  requires {shape('p_s__0', 'stack')}", f"  requires {int_range('res')}", f"  requires {shape('hv_0_m0_pre', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    o += ["// well-formedness of the contract of C/C++ function `stack_dispose`", f"method {F_DISPOSE}__wf(p_s__0: Ref) // cerastes:struct-types p_s__0=struct_1_stack",
          f"  requires {shape('p_s__0', 'stack')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    o += ["// well-formedness of the contract of C/C++ function `main`", f"method {F_MAIN}__wf(res: Int)", f"  requires {int_range('res')}", "  decreases", "{",
          "  // the contract has nothing that can be undefined", "}", ""]
    return o


def parts_a(create=None, push_kw=None, pop_kw=None, disp_kw=None, main_kw=None, ndispose="base"):
    return [predicate_list(), create_stack(create), push(push_kw), pop(pop_kw), nodes_dispose(ndispose), stack_dispose(disp_kw), main_prog(main_kw), B.prelude(),
            wf_ndispose(), wf_all()]


# two nodes opened and handed over (item 8's one node deep; item 9's written fold)
F_PEEK = "f_peek_two__12"


def peek_two(written_fold=False):
    n, m = "v_n__0", "v_m__1"
    body = [f"{n} := p_n__0", live_use(n), f"if (((({n} != null) ? 1 : 0)) != 0) {{"]
    inner = guarded_unfold(n) + read_ptr("t__0", n, 0) + [live_use("t__0"), f"{m} := t__0", live_use(m), f"if (((({m} != null) ? 1 : 0)) != 0) {{"]
    inner += indent(guarded_unfold(m) + read_int("t__1", m, 1) + (["// the written CERASTES_FOLD(cerastes_owns_block(m)) (item 9)"] + written_fold_stmt(m) if written_fold else []))
    inner += ["}"]
    body += indent(inner) + ["}"]
    body += list_rows("p_n__0", [], msg="return")
    body += end_rows("false", "(x == p_n__0)")
    return method(F_PEEK, "p_n__0: Ref", None, "p_n__0=struct_0_node", [shape("p_n__0", "node"), list_unit("p_n__0")], [list_unit("p_n__0")], body,
                  [f"{n}: Ref", f"{m}: Ref", "t__0: Ref", "t__1: Int"], "peek_two")


def written_fold_stmt(v):
    return written_fold(v)


def wf_peek():
    return ["// well-formedness of the contract of C/C++ function `peek_two`", f"method {F_PEEK}__wf(p_n__0: Ref) // cerastes:struct-types p_n__0=struct_0_node",
            f"  requires {shape('p_n__0', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]


def parts_peek(written_fold=False):
    return [predicate_list(), peek_two(written_fold), wf_peek()]


# ---------------------------------------------------------------------------------------------------------------------
# (c) hand-written callers that reach a state the contracts must not accept
def init_node(x, nextv, val=0):
    """writes the two cells of a freshly allocated node (the encoder's store lines, without the value rule)"""
    return [f"assert {x} != null", f"t__c0 := {L(x, 0)}", f"assert !((perm(t__c0.{VP}) != write) || (perm(t__c0.{DP}) != write))", f"t__c0.{VP} := {nextv}", f"t__c0.{DP} := true",
            f"t__c1 := {L(x, 1)}", "assert !((perm(t__c1.v_int) != write) || (perm(t__c1.d_int) != write))", f"t__c1.v_int := {val}", "t__c1.d_int := true"]


def alloc_node(v, t):
    return [f"{t} := {F_MALLOC_N}()", live_use(t), f"{v} := {t}", live_use(v)] + abort_if_null(v) + [f"assert {v} != null"]


F_TOUCH2, F_TWOL = "f_touch2__13", "f_two_lists__14"


def touch2_decl():
    a, b = "p_a__0", "p_b__1"
    req = [shape(a, "node"), site_line(a, "node"), list_unit(cellv(a)), shape(b, "node"), site_line(b, "node"), list_unit(cellv(b))]
    o = ["// C/C++ function `touch2` (two block sites, each with the list its `next` owns; a bodiless contract for the spike)", f"method {F_TOUCH2}({a}: Ref, {b}: Ref) // cerastes:struct-types {a}=struct_0_node {b}=struct_0_node"]
    o += [f"  requires {r}" for r in req] + [f"  ensures {site_line(a, 'node')}", f"  ensures {list_unit(cellv(a))}", f"  ensures {site_line(b, 'node')}", f"  ensures {list_unit(cellv(b))}", "  decreases _", ""]
    return o


def two_lists_decl():
    a, b = "p_a__0", "p_b__1"
    o = ["// C/C++ function `two_lists` (two list instances over pointer parameters; a bodiless contract for the spike)", f"method {F_TWOL}({a}: Ref, {b}: Ref) // cerastes:struct-types {a}=struct_0_node {b}=struct_0_node",
         f"  requires {shape(a, 'node')}", f"  requires {list_unit(a)}", f"  requires {shape(b, 'node')}", f"  requires {list_unit(b)}", f"  ensures {list_unit(a)}", f"  ensures {list_unit(b)}", "  decreases _", ""]
    return o


def bad_leaf_in_site():
    s = "v_s__0"
    body = [f"t__0 := {F_CREATE}()", live_use("t__0"), f"{s} := t__0", f"assert {s} != null", f"t__1 := {L(s, 0)}", f"assert !((perm(t__1.{VP}) != write) || (perm(t__1.{DP}) != write))",
            "// hand-written: s->head := (struct node *)s; the value rule passes (the block of s is held), the lifetime row of the pointer is left out", f"t__1.{VP} := {s}", f"t__1.{DP} := true"]
    body += stack_call(F_PUSH, s, args=f"{s}, 1")
    body += ["res := 0"] + end_rows("false", "false")
    return method("f_bad_leaf_in_site__15", "", "res: Int", "", [], [int_range("res")], body, [f"{s}: Ref", "t__0: Ref", "t__1: Ref"], "bad_leaf_in_site")


def bad_next_itself():
    n = "v_n__0"
    body = alloc_node(n, "t__0") + [f"t__c0 := {L(n, 0)}", f"assert !((perm(t__c0.{VP}) != write) || (perm(t__c0.{DP}) != write))", "// the value rule passes (the block is held): n->next = n"]
    body += [f"t__c0.{VP} := {n}", f"t__c0.{DP} := true", f"t__c1 := {L(n, 1)}", "assert !((perm(t__c1.v_int) != write) || (perm(t__c1.d_int) != write))", "t__c1.v_int := 1", "t__c1.d_int := true"]
    body += ["// CERASTES_FOLD(cerastes_owns_block(n)): the nested row needs the list n->next owns, which is n itself"] + written_fold(n)
    body += end_rows("false", f"(x == {n})")
    return method("f_bad_next_itself__16", "", None, "", [], [], body, [f"{n}: Ref", "t__0: Ref", "t__c0: Ref", "t__c1: Ref"], "bad_next_itself")


def bad_second_site():
    a, b = "v_a__0", "v_b__1"
    body = alloc_node(a, "t__0") + alloc_node(b, "t__1") + ["v_z__2 := null", "// CERASTES_FOLD(cerastes_owns_block(z)) of a local that is NULL: the null instance the hand-over's nested row needs"] + written_fold("v_z__2")
    body += init_node(b, "v_z__2") + init_node(a, b)
    body += [f"assert {shape(a, 'node')}", f"assert {shape(b, 'node')}"] + site_rows(a, "node") + site_rows(b, "node")
    body += list_rows(cellv(a), [a, b], msg="call") + list_rows(cellv(b), [a, b], msg="call") + [live_use(a), live_use(b), f"{F_TOUCH2}({a}, {b})"]
    body += end_rows("false", "false")
    return method("f_bad_second_site__17", "", None, "", [], [], body, [f"{a}: Ref", f"{b}: Ref", "v_z__2: Ref", "t__0: Ref", "t__1: Ref", "t__c0: Ref", "t__c1: Ref"], "bad_second_site")


def bad_two_instances():
    s, h = "v_s__0", "v_h__1"
    body = [f"t__0 := {F_CREATE}()", live_use("t__0"), f"{s} := t__0"] + stack_call(F_PUSH, s, args=f"{s}, 1")
    body += read_ptr("t__1", s, 0) + [live_use("t__1"), f"{h} := t__1"]
    body += [f"assert {shape(h, 'node')}", f"assert {shape(h, 'node')}"] + held_rows(h) + held_rows(h) + [f"assert {h} != {h}", live_use(h), live_use(h), f"{F_TWOL}({h}, {h})"]
    body += end_rows("false", "false")
    return method("f_bad_two_instances__18", "", None, "", [], [], body, [f"{s}: Ref", f"{h}: Ref", "t__0: Ref", "t__1: Ref"], "bad_two_instances")


def wf_bad():
    return ["// well-formedness of the contract of C/C++ function `touch2`", f"method {F_TOUCH2}__wf(p_a__0: Ref, p_b__1: Ref) // cerastes:struct-types p_a__0=struct_0_node p_b__1=struct_0_node",
            f"  requires {shape('p_a__0', 'node')}", f"  requires {shape('p_b__1', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]


# ---------------------------------------------------------------------------------------------------------------------
# (d) an inserted unfold through a pointer of unknown alias: q = c ? a : b over two held instances
F_ALIAS = "f_alias__19"


def alias_fn(second=False):
    a, b, q = "v_a__0", "v_b__1", "v_q__3"
    body = [f"{a} := p_a__0", f"{b} := p_b__1", f"v_c__2 := p_c__2", live_use(a), live_use(b)]
    body += [f"{q} := (v_c__2 != 0) ? {a} : {b}", live_use(q), f"if (((({q} != null) ? 1 : 0)) != 0) {{"]
    body += indent(guarded_unfold(q) + read_int("t__0", q, 1) + (guarded_unfold(q, first=False) + read_int("t__0", q, 1) if second else []))
    body += ["}"]
    body += list_rows("p_a__0", [], msg="return") + list_rows("p_b__1", [], msg="return") + ["assert p_a__0 != p_b__1"]
    body += end_rows("false", "(x == p_a__0) || (x == p_b__1)")
    req = [shape("p_a__0", "node"), shape("p_b__1", "node"), "p_a__0 != null", "p_b__1 != null", list_unit("p_a__0"), list_unit("p_b__1"), int_range("p_c__2")]
    ens = [list_unit("p_a__0"), list_unit("p_b__1")]
    return method(F_ALIAS, "p_a__0: Ref, p_b__1: Ref, p_c__2: Int", None, "p_a__0=struct_0_node p_b__1=struct_0_node", req, ens, body,
                  ["v_a__0: Ref", "v_b__1: Ref", "v_c__2: Int", "v_q__3: Ref", "t__0: Int"], "alias")


def wf_alias():
    return ["// well-formedness of the contract of C/C++ function `alias`", f"method {F_ALIAS}__wf(p_a__0: Ref, p_b__1: Ref, p_c__2: Int) // cerastes:struct-types p_a__0=struct_0_node p_b__1=struct_0_node",
            f"  requires {shape('p_a__0', 'node')}", f"  requires {shape('p_b__1', 'node')}", f"  requires {int_range('p_c__2')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]


# ---------------------------------------------------------------------------------------------------------------------
# (e)(i): two instances held (a, b) and a third pointer p that is not held: the user's permission row, with --exhaleMode=2 alone
F_E = "f_e__20"


def e_fn(kind):
    a, b, p = "p_a__0", "p_b__1", "p_p__2"
    body = ["v_p__3 := p_p__2"]
    ex_back = lambda v: ["assert forperm t: Ref [t.tok] :: false", f"assert forperm x: Ref [{PL}(x)] :: (x == null) || (x == {v})"]
    decl = ["v_p__3: Ref", "v_next__4: Ref", "t__0: Ref", "v_q__5: Ref", "v_m__6: Ref", "t__1: Ref", "t__2: Ref"]
    if kind == "loop_entry":
        body += fold_on_demand("v_p__3", "loop entry") + held_rows("v_p__3")
        n = "v_p__3"
        loop = ["while (true)"] + [f"  invariant {shape0(n)}", f"  invariant {list_unit(n)}", "  {"] 
        loop = ["while (true)", f"  invariant {shape0(n)}", f"  invariant {list_unit(n)}", f"  decreases {PL}({n})", "{"]
        lb = [live_use(n), f"if (!((({n} != null) ? 1 : 0) != 0)) {{", "  goto l_brk__1", "}"] + guarded_unfold(n) + read_ptr("t__0", n, 0) + [live_use("t__0"), "v_next__4 := t__0"]
        lb += guarded_unfold(n, first=False) + free_rows(n, "node", F_FREE_N) + [live_use("v_next__4"), f"{n} := v_next__4"]
        lb += fold_on_demand(n, "back edge") + held_rows(n) + ["assert forperm t: Ref [t.tok] :: false", f"assert forperm x: Ref [{PL}(x)] :: (x == null) || (x == {n}) || (x == p_a__0) || (x == p_b__1)"]
        body += loop + indent(lb) + ["}", "label l_brk__1"]
    elif kind == "call_held":
        body += [f"assert {shape('v_p__3', 'node')}"] + list_rows("v_p__3", [], msg="call") + [live_use("v_p__3"), f"{F_NDISPOSE}(v_p__3)"]
    elif kind == "fold_nested":
        body += alloc_node("v_m__6", "t__1") + init_node("v_m__6", "v_p__3") + ["// CERASTES_FOLD(cerastes_owns_block(m)): m->next is the unheld p"] + written_fold("v_m__6")
        decl += ["t__c0: Ref", "t__c1: Ref"]
    elif kind == "ternary":
        body = ["v_p__3 := (p_c__3 != 0) ? p_a__0 : p_b__1"]
        n = "v_p__3"
        body += fold_on_demand(n, "loop entry") + held_rows(n)
        loop = ["while (true)", f"  invariant {shape0(n)}", f"  invariant {list_unit(n)}", f"  decreases {PL}({n})", "{"]
        lb = [live_use(n), f"if (!((({n} != null) ? 1 : 0) != 0)) {{", "  goto l_brk__1", "}"] + guarded_unfold(n) + read_ptr("t__0", n, 0) + [live_use("t__0"), "v_next__4 := t__0"]
        lb += guarded_unfold(n, first=False) + free_rows(n, "node", F_FREE_N) + [live_use("v_next__4"), f"{n} := v_next__4"]
        lb += fold_on_demand(n, "back edge") + held_rows(n) + ["assert forperm t: Ref [t.tok] :: false", f"assert forperm x: Ref [{PL}(x)] :: (x == null) || (x == {n}) || (x == p_a__0) || (x == p_b__1)"]
        body += loop + indent(lb) + ["}", "label l_brk__1"]
    if kind == "ternary":
        body += end_rows("false", "(x == p_a__0) || (x == p_b__1)")
        params, req = "p_a__0: Ref, p_b__1: Ref, p_c__3: Int", [shape(a, "node"), shape(b, "node"), "p_a__0 != null", "p_b__1 != null", list_unit(a), list_unit(b), int_range("p_c__3")]
        ens = []
        decl = decl
    else:
        body += end_rows("false", "(x == p_a__0) || (x == p_b__1)" + (" || (x == v_m__6)" if kind == "fold_nested" else ""))
        params, req = "p_a__0: Ref, p_b__1: Ref, p_p__2: Ref", [shape(a, "node"), shape(b, "node"), shape(p, "node"), "p_a__0 != null", "p_b__1 != null", list_unit(a), list_unit(b)]
        ens = []
    return method(F_E, params, None, "p_a__0=struct_0_node p_b__1=struct_0_node" + (" p_p__2=struct_0_node" if kind != "ternary" else ""), req, ens, body, decl, "e_" + kind)


def wf_e(kind):
    ps = "p_a__0: Ref, p_b__1: Ref, p_c__3: Int" if kind == "ternary" else "p_a__0: Ref, p_b__1: Ref, p_p__2: Ref"
    o = ["// well-formedness of the contract of C/C++ function `e`", f"method {F_E}__wf({ps}) // cerastes:struct-types p_a__0=struct_0_node p_b__1=struct_0_node" + ("" if kind == "ternary" else " p_p__2=struct_0_node"),
         f"  requires {shape('p_a__0', 'node')}", f"  requires {shape('p_b__1', 'node')}"]
    o += [f"  requires {int_range('p_c__3')}"] if kind == "ternary" else [f"  requires {shape('p_p__2', 'node')}"]
    return o + ["  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]


def parts_e(kind):
    return [predicate_list(), nodes_dispose("base"), e_fn(kind), B.prelude(), wf_ndispose(), wf_e(kind)]


def alias_open_fn():
    """(d): a is opened by an inserted unfold, b is another held instance of unknown alias with a; a second dereference of a must not open anything"""
    a = "v_a__0"
    body = [f"{a} := p_a__0", live_use(a)] + guarded_unfold(a) + read_int("t__0", a, 1) + guarded_unfold(a, first=False) + read_int("t__0", a, 1)
    body += list_rows("p_a__0", [], msg="return") + list_rows("p_b__1", [], msg="return") + ["assert p_a__0 != p_b__1"] + end_rows("false", "(x == p_a__0) || (x == p_b__1)")
    req = [shape("p_a__0", "node"), shape("p_b__1", "node"), "p_a__0 != null", "p_b__1 != null", list_unit("p_a__0"), list_unit("p_b__1")]
    return method(F_ALIAS, "p_a__0: Ref, p_b__1: Ref", None, "p_a__0=struct_0_node p_b__1=struct_0_node", req, [list_unit("p_a__0"), list_unit("p_b__1")], body, ["v_a__0: Ref", "t__0: Int"], "alias_open")


def wf_alias_open():
    return ["// well-formedness of the contract of C/C++ function `alias_open`", f"method {F_ALIAS}__wf(p_a__0: Ref, p_b__1: Ref) // cerastes:struct-types p_a__0=struct_0_node p_b__1=struct_0_node",
            f"  requires {shape('p_a__0', 'node')}", f"  requires {shape('p_b__1', 'node')}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
