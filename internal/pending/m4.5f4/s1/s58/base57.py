#!/usr/bin/env python3
"""S57 generator: hand-written Viper in the emitted style of record 0070 (plan .claude/plans/m4-5f2-recursive-predicates.md section 2, items 3 to 12).
Every statement line that the encoder already writes is taken from the encoder's own output for the nearest program (tmpl/ops.c, tmpl/ops.vpr: stack.c's operations
over cerastes_owns_block, and tmpl/pred_get_inc.vpr: M4.5f1's predicate/getter form); only what record 0070 adds is written by hand here.
Usage: gen_s57.py  (writes out/*.vpr)"""
import os, sys, textwrap

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "out")
VP = "v_ptr_struct_0_node"
DP = "d_ptr_struct_0_node"
MIN = "(-2147483648)"
MAX = "2147483647"
LMIN = "(-9223372036854775808)"
LMAX = "9223372036854775807"

# ids
PN, PS = "P_nodes__0", "P_stack__1"
GN, GS = "pg_nodes_count__2", "pg_stack_count__3"
F_CREATE, F_PUSH, F_POP, F_DISPOSE, F_MAIN = "f_create_stack__4", "f_stack_push__5", "f_stack_pop__6", "f_stack_dispose__7", "f_main__8"
F_POPN, F_ISEMPTY, F_NSUM, F_SSUM = "f_stack_popn__9", "f_stack_is_empty__10", "f_nodes_get_sum__11", "f_stack_get_sum__12"
F_MALLOC_S, F_MALLOC_N, F_ABORT, F_FREE_N, F_FREE_S = "f_malloc__13", "f_malloc__14", "f_abort__15", "f_free__16", "f_free__17"


def L(x, k):
    return f"loc(member({x}, {k}), 0)"


def shape0(x):
    return f"(({x} == null) || ((({x} == loc(block_of({x}), offset_of({x}))) && (0 <= offset_of({x}))) && (offset_of({x}) <= len(block_of({x})))))"


def lens(x, T):
    if T == "stack":
        return f"(len(member({x}, 0)) == 1)"
    return f"((len(member({x}, 0)) == 1) && (len(member({x}, 1)) == 1))"


def shape(x, T):
    return f"{shape0(x)} && ((({x} != null) && (offset_of({x}) < len(block_of({x})))) ==> {lens(x, T)})"


def ptr_range(v):
    return f"({shape0(v)} && ((({v} != null) && (offset_of({v}) < len(block_of({v})))) ==> {lens(v, 'node')}))"


def int_range(v):
    return f"((({MIN}) <= {v}) && ({v} <= {MAX}))"


def chain(cs):
    r = cs[0]
    for y in cs[1:]:
        r = f"({r}) && ({y})"
    return r


def members(T):
    return [("ptr", 0)] if T == "stack" else [("ptr", 0), ("int", 1)]


def block(x, T, lv=True, flags=True):
    c = [f"({x} != null) && {shape0(x)}", f"offset_of({x}) == 0", f"acc(loc(block_of({x}), (-1)).tok)", f"loc(block_of({x}), (-1)).tok",
         f"lvloc(block_of({x})) == loc(block_of({x}), (-2))"]
    if lv:
        c.append(f"acc(lvloc(block_of({x})).lv)")
    c.append(f"(len(block_of({x})) == 1) && {lens(x, T)}")
    for kind, k in members(T):
        if kind == "ptr":
            c += [f"acc({L(x, k)}.{VP})", f"acc({L(x, k)}.{DP})", f"{L(x, k)}.{DP} ==> {ptr_range(f'{L(x, k)}.{VP}')}"]
        else:
            c += [f"acc({L(x, k)}.v_int)", f"acc({L(x, k)}.d_int)", f"{L(x, k)}.d_int ==> {int_range(f'{L(x, k)}.v_int')}"]
    if flags:
        for kind, k in members(T):
            c.append(f"{L(x, k)}.{DP if kind == 'ptr' else 'd_int'}")
    return c


def leaf(x):
    """the link leaf of the predicate's pointer parameter x (member 0)"""
    return f"{L(x, 0)}.{VP}"


# ----- units (item 3): an instance wherever it stands
def unit(P, x, nullable):
    if nullable:
        return f"acc({P}({x}), write) && (({x} != null) ==> acc(lvloc(block_of({x})).lv, write))"
    return f"({x} != null) && acc({P}({x}), write) && acc(lvloc(block_of({x})).lv, write)"


def gval(G, P, x, extra_guard=None):
    """(G ? pg(x) : d) for the contract's instance x"""
    return f"((({x} == {x})) ? {G}({x}) : 0)"


# ----- predicates (item 3)
def predicate_nodes(unguarded_liveness=False):
    nb = block("p", "node", lv=False)
    nested = f"acc({PN}({leaf('p')}), write) && (({leaf('p')} != null) ==> acc(lvloc(block_of({leaf('p')})).lv, write))"
    clause = f"{GN}({leaf('p')}) < {MAX}"
    return [f"// C/C++ predicate `nodes` (nullable: the guard; one nested instance; one value clause)",
            f"predicate {PN}(p: Ref) {{", f"  (p != null) ==> (({chain(nb)}) && ({nested}) && ({clause}))", "}", ""]


def predicate_stack():
    nb = block("p", "stack", lv=False)
    nested = f"acc({PN}({leaf('p')}), write) && (({leaf('p')} != null) ==> acc(lvloc(block_of({leaf('p')})).lv, write))"
    return [f"// C/C++ predicate `stack` (one nested instance of `nodes`)", f"predicate {PS}(p: Ref) {{", f"  ({chain(nb)}) && ({nested})", "}", ""]


# ----- getters (item 8)
def ens_line(lower, upper):
    parts = (["0 <= result"] if lower else []) + ([f"result <= {MAX}"] if upper else [])
    return ["  ensures " + " && ".join(parts)] if parts else []


def getter_nodes(self_app=False, lower=True, upper=True):
    """pg_nodes_count: the recursive getter.  self_app: the (wrong) application on the instance itself (S57 (b) twin)"""
    arg = "p_n__0" if self_app else f"{L('p_n__0', 0)}.{VP}"
    return [f"// C/C++ function `nodes_count` (a getter, record 0070 item 8: recursive, with `decreases nodes(n)` and an `ensures`)",
            f"function {GN}(p_n__0: Ref): Int // cerastes:result {MIN[1:-1]} {MAX}",
            f"  requires acc({PN}(p_n__0), wildcard)",
            *ens_line(lower, upper),
            f"  decreases {PN}(p_n__0)",
            "{",
            f"  unfolding acc({PN}(p_n__0), wildcard) in ((p_n__0 == null) ? 0 : (1 + (p_n__0 != null ?",
            f"    {GN}({arg}) : 0)))",
            "}", ""]


def getter_stack(lower=True, upper=True):
    return [f"// C/C++ function `stack_count` (a getter over the nested instance's argument; no measure: it applies no getter of its own kind)",
            f"function {GS}(p_s__0: Ref): Int // cerastes:result {MIN[1:-1]} {MAX}",
            f"  requires acc({PS}(p_s__0), wildcard)",
            *ens_line(lower, upper),
            "  decreases",
            "{",
            f"  unfolding acc({PS}(p_s__0), wildcard) in {GN}({L('p_s__0', 0)}.{VP})",
            "}", ""]


def hv_ptr_wf(h):
    return ptr_range(h)


def getter_wf_nodes():
    h = "hv_0_m0_pre"
    app = f"hva_pg_nodes_count__2__wf__{GN}_pre"
    app = "hva_pg_nodes_count__2__pg_nodes_count__2_pre"
    return ["// cerastes:domain-ok 0061", f"domain Hvq_pg_nodes_count__2 {{", f"  function {app}(x0: Ref): Int", "}", "",
            "// well-formedness of the contract of C/C++ function `nodes_count`",
            f"method pg_nodes_count__2__wf(p_n__0: Ref, res: Int, {h}: Ref) // cerastes:struct-types p_n__0=struct_0_node {h}=struct_0_node",
            f"  requires {shape('p_n__0', 'node')}",
            f"  requires {int_range('res')}",
            f"  requires (p_n__0 != null) ==> {hv_ptr_wf(h)}",
            f"  requires {int_range(f'{app}({h})')}",
            f"  requires (p_n__0 != null) ==> ((((p_n__0 != null) && {shape0('p_n__0')}) && (offset_of(p_n__0) == 0)) && (lvloc(block_of(p_n__0)) == loc(block_of(p_n__0), (-2)))) && ((len(block_of(p_n__0)) == 1) && {lens('p_n__0', 'node')})",
            f"  requires (p_n__0 != null) ==> ({app}({h}) < {MAX})",
            "  decreases",
            "{",
            f"  assert (!(p_n__0 == null)) ==> (p_n__0 != null)",
            f"  assert (!(p_n__0 == null)) ==> (!((1 + {app}({h}) < {MIN}) || ({MAX} < 1 + {app}({h}))))",
            "}", ""]


def getter_wf_stack():
    h = "hv_0_m0_pre"
    app = "hva_pg_stack_count__3__pg_nodes_count__2_pre"
    return ["// cerastes:domain-ok 0061", f"domain Hvq_pg_stack_count__3 {{", f"  function {app}(x0: Ref): Int", "}", "",
            "// well-formedness of the contract of C/C++ function `stack_count`",
            f"method pg_stack_count__3__wf(p_s__0: Ref, res: Int, {h}: Ref) // cerastes:struct-types p_s__0=struct_1_stack {h}=struct_0_node",
            f"  requires {shape('p_s__0', 'stack')}",
            f"  requires {int_range('res')}",
            f"  requires {hv_ptr_wf(h)}",
            f"  requires {int_range(f'{app}({h})')}",
            f"  requires (((p_s__0 != null) && {shape0('p_s__0')}) && (offset_of(p_s__0) == 0) && (lvloc(block_of(p_s__0)) == loc(block_of(p_s__0), (-2)))) && ((len(block_of(p_s__0)) == 1) && {lens('p_s__0', 'stack')})",
            "  decreases",
            "{",
            "  // the value is one application of a getter over the nested instance: nothing that can be undefined",
            "}", ""]


# ----- the prelude: malloc, abort, free for the two types (as the encoder writes them, from tmpl/ops.vpr)
def prelude():
    o = []
    for name, T, st, sz in ((F_MALLOC_S, "stack", "struct_1_stack", "struct stack (8 bytes)"), (F_MALLOC_N, "node", "struct_0_node", "struct node (16 bytes)")):
        o += ["// C/C++ function `malloc`",
              f"// cerastes:trusted-contract vlibc: malloc returns NULL or the start of a new allocation of size bytes, its contents indeterminate (C23 7.24.3.6); typed view: one {sz}, decision 0047",
              f"method {name}() returns (res: Ref) // cerastes:struct-types res={st}",
              f"  ensures {shape('res', T)}",
              f"  ensures (!(res == null)) ==> ({chain(block('res', T, lv=True, flags=False))})",
              "  decreases _", ""]
    o += ["// C/C++ function `abort`", "// cerastes:trusted-contract vlibc: abort never returns (C23 7.24.4.1)", f"method {F_ABORT}()", "  ensures false", "  decreases _", ""]
    for name, T, st, sz in ((F_FREE_N, "node", "struct_0_node", "struct node (16 bytes)"), (F_FREE_S, "stack", "struct_1_stack", "struct stack (8 bytes)")):
        o += ["// C/C++ function `free`",
              f"// cerastes:trusted-contract vlibc: free ends the allocation ptr is the start of; free(NULL) does nothing (C23 7.24.3.3); typed view: one {sz}, decision 0047",
              f"method {name}(p_ptr__0: Ref) // cerastes:struct-types p_ptr__0={st}",
              f"  requires {shape('p_ptr__0', T)}",
              f"  requires (!(p_ptr__0 == null)) ==> ({chain(block('p_ptr__0', T, lv=True, flags=False))})",
              "  decreases _", ""]
    # their wf methods
    for name, T, st, res in ((F_MALLOC_S, "stack", "struct_1_stack", "res"), (F_MALLOC_N, "node", "struct_0_node", "res")):
        o += ["// well-formedness of the contract of C/C++ function `malloc`", f"method {name}__wf(res: Ref) // cerastes:struct-types res={st}",
              f"  requires {shape('res', T)}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    o += ["// well-formedness of the contract of C/C++ function `abort`", f"method {F_ABORT}__wf()", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    for name, T, st in ((F_FREE_N, "node", "struct_0_node"), (F_FREE_S, "stack", "struct_1_stack")):
        o += ["// well-formedness of the contract of C/C++ function `free`", f"method {name}__wf(p_ptr__0: Ref) // cerastes:struct-types p_ptr__0={st}",
              f"  requires {shape('p_ptr__0', T)}", "  decreases", "{", "  // the contract has nothing that can be undefined", "}", ""]
    return o


HEAD = """field v_int: Int
field d_int: Bool
field v_ptr_struct_0_node: Ref
field d_ptr_struct_0_node: Bool
field tok: Bool
field lv: Bool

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


# ----- statement-row helpers (the encoder's lines, from tmpl/ops.vpr)
def ptr_use(t, T):
    """a loaded pointer that is stored or passed (tmpl/ops.vpr push)"""
    return f"assert ({t} != null) ==> (!((!(perm(lvloc(block_of({t})).lv) > none)) || (!({shape(t, T)}))))"


def live_use(t):
    return f"assert ({t} != null) ==> (perm(lvloc(block_of({t})).lv) > none)"


def read_ptr(dst, x, k=0):
    """dst := x->m (a pointer leaf), the rows of ops.vpr's pop"""
    return [f"assert {x} != null", f"assert perm({L(x, k)}.{VP}) > none", f"assert {L(x, k)}.{DP}", f"{dst} := {L(x, k)}.{VP}"]


def read_int(dst, x, k=1):
    return [f"assert {x} != null", f"assert perm({L(x, k)}.v_int) > none", f"assert {L(x, k)}.d_int", f"{dst} := {L(x, k)}.v_int"]


def free_rows(x, T, fn):
    """the rows before a call of free (the callee's `requires` is a block atom: block_call_rows), then the call"""
    o = [f"assert {shape(x, T)}"]
    g = f"(!({x} == null)) ==> "
    o += [f"assert {g}({shape0(x)})", f"assert {g}(!((perm(loc(block_of({x}), (-1)).tok) != write) || (!loc(block_of({x}), (-1)).tok)))",
          f"assert {g}(offset_of({x}) == 0)", f"assert {g}(lvloc(block_of({x})) == loc(block_of({x}), (-2)))", f"assert {g}(perm(lvloc(block_of({x})).lv) == write)",
          f"assert {g}((len(block_of({x})) == 1) && {lens(x, T)})"]
    for kind, k in members(T):
        if kind == "ptr":
            o += [f"assert {g}(!((perm({L(x, k)}.{VP}) != write) || (perm({L(x, k)}.{DP}) != write)))",
                  f"assert {g}({L(x, k)}.{DP} ==> {ptr_range(f'{L(x, k)}.{VP}')})"]
        else:
            o += [f"assert {g}(!((perm({L(x, k)}.v_int) != write) || (perm({L(x, k)}.d_int) != write)))",
                  f"assert {g}({L(x, k)}.d_int ==> {int_range(f'{L(x, k)}.v_int')})"]
    o.append(f"{fn}({x})")
    return o


def fold_block_rows(x, T, g):
    """the rows of a `fold` of a predicate over a block atom (0069 item 6: no liveness row), each under g"""
    o = [f"assert {g}({shape0(x)})", f"assert {g}(!((perm(loc(block_of({x}), (-1)).tok) != write) || (!loc(block_of({x}), (-1)).tok)))",
         f"assert {g}(offset_of({x}) == 0)", f"assert {g}(lvloc(block_of({x})) == loc(block_of({x}), (-2)))",
         f"assert {g}((len(block_of({x})) == 1) && {lens(x, T)})"]
    for kind, k in members(T):
        if kind == "ptr":
            o += [f"assert {g}(!((perm({L(x, k)}.{VP}) != write) || (perm({L(x, k)}.{DP}) != write)))", f"assert {g}({L(x, k)}.{DP})",
                  f"assert {g}({L(x, k)}.{DP} ==> {ptr_range(f'{L(x, k)}.{VP}')})"]
        else:
            o += [f"assert {g}(!((perm({L(x, k)}.v_int) != write) || (perm({L(x, k)}.d_int) != write)))", f"assert {g}({L(x, k)}.d_int)",
                  f"assert {g}({L(x, k)}.d_int ==> {int_range(f'{L(x, k)}.v_int')})"]
    return o


def fold_nodes(x, skip_value=False, skip_held=False):
    """`fold nodes(x)` (nullable): every row under x != null ==>, in the body's order (0070 item 6); x may be the constant null"""
    g = f"({x} != null) ==> "
    o = [f"assert {shape(x, 'node')}"] if x != "null" else []
    o += fold_block_rows(x, "node", g)
    nl = leaf(x)
    if not skip_held:
        o.append(f"assert {g}(perm({PN}({nl})) >= write)")
    o.append(f"assert {g}(({nl} != null) ==> (perm(lvloc(block_of({nl})).lv) == write))")
    if not skip_value:
        o.append(f"assert {g}({GN}({nl}) < {MAX})")
    o.append(f"fold acc({PN}({x}), write)")
    return o


def fold_stack(x, skip_held=False):
    o = [f"assert {shape(x, 'stack')}", f"assert {x} != null"]
    o += fold_block_rows(x, "stack", "")
    nl = leaf(x)
    if not skip_held:
        o.append(f"assert perm({PN}({nl})) >= write")
    o.append(f"assert ({nl} != null) ==> (perm(lvloc(block_of({nl})).lv) == write)")
    o.append(f"fold acc({PS}({x}), write)")
    return o


def unfold(P, x):
    return [f"assert perm({P}({x})) >= write", f"unfold acc({P}({x}), write)"]


# ----- instance rows at a call and a return (0070 item 4)
def inst_rows(insts):
    """insts: list of (P, x, nullable, T): held, non-null (not nullable), liveness, then a != b per pair"""
    o = []
    for (P, x, nullable, T) in insts:
        o.append(f"assert perm({P}({x})) >= write")
        if not nullable:
            o.append(f"assert {x} != null")
            o.append(f"assert perm(lvloc(block_of({x})).lv) == write")
        else:
            o.append(f"assert ({x} != null) ==> (perm(lvloc(block_of({x})).lv) == write)")
    for i in range(len(insts)):
        for j in range(i + 1, len(insts)):
            o.append(f"assert {insts[i][1]} != {insts[j][1]}")
    return o


def call(fn, args_T, insts, vals, lhs=None, extra_pre=None, argtxt=None):
    """rows of a call whose callee's contract holds instances: the arguments' shape rows, the instance rows, the callee's value rows, the liveness use rows, the call"""
    o = []
    for (x, T) in args_T:
        o.append(f"assert {shape(x, T)}")
    o += inst_rows(insts)
    for (P, x, nullable, T) in insts:
        if True:
            pass
    o += (extra_pre or [])
    o += vals
    for (x, T) in args_T:
        if x not in ("null",) and not x.isdigit():
            o.append(live_use(x))
    a = argtxt if argtxt is not None else ", ".join(x for x, T in args_T)
    o.append(f"{lhs + ' := ' if lhs else ''}{fn}({a})")
    return o


def ret_rows(x, P, T, nullable, G, vals, extra_after=None):
    o = [f"assert {shape(x, T)}", f"assert perm({P}({x})) >= write"]
    if not nullable:
        o += [f"assert {x} != null", f"assert perm(lvloc(block_of({x})).lv) == write"]
    else:
        o.append(f"assert ({x} != null) ==> (perm(lvloc(block_of({x})).lv) == write)")
    o += vals
    return o


def gv(G, x):
    return f"((({x} == {x})) ? {G}({x}) : 0)"


def indent(lines, n=2):
    return [(" " * n + l if l else l) for l in lines]


def method(name, params, rets, structs, requires, ensures, body, decl_vars, comment, decreases="decreases"):
    h = f"method {name}({params})" + (f" returns ({rets})" if rets else "")
    if structs:
        h += f" // cerastes:struct-types {structs}"
    o = [f"// C/C++ function `{comment}`", h]
    o += [f"  requires {r}" for r in requires]
    o += [f"  ensures {e}" for e in ensures]
    o.append(f"  {decreases}")
    o.append("{")
    o += [f"  var {v}" for v in decl_vars]
    o += indent(body)
    o.append("}")
    o.append("")
    return o


def endrows(P_exempt):
    """the leak rows at a function's end (item 7): the token row and, per read predicate, the predicate row"""
    o = ["goto l_end", "assert false", "label l_end", "assert forperm t: Ref [t.tok] :: false"]
    for P, ex in P_exempt:
        o.append(f"assert forperm x: Ref [{P}(x)] :: {ex}")
    return o


# =====================================================================================================================
# stack.c's functions (port.md), in the emitted style
def abort_if_null(v):
    return [f"if ((({v} == null) ? 1 : 0) != 0) {{", f"  {F_ABORT}()", "}"]


def create_stack():
    s = "v_s__0"
    body = ["t__0 := " + F_MALLOC_S + "()", live_use("t__0"), f"{s} := t__0", live_use(s)] + abort_if_null(s)
    body += [f"assert {s} != null", f"t__1 := {L(s, 0)}", f"assert !((perm(t__1.{VP}) != write) || (perm(t__1.{DP}) != write))", f"t__1.{VP} := null", f"t__1.{DP} := true"]
    body += fold_nodes("null")
    body += fold_stack(s)
    body += [live_use(s), f"res := {s}"]
    body += ret_rows("res", PS, "stack", False, GS, [f"assert perm({PS}(res)) > none", f"assert {gv(GS, 'res')} == 0"])
    body += endrows([(PS, "(x == res)"), (PN, "false")])
    return method(F_CREATE, "", "res: Ref", "res=struct_1_stack" if False else "res=struct_1_stack",
                  [], [shape("res", "stack"), unit(PS, "res", False), f"{gv(GS, 'res')} == 0"], body,
                  [f"{s}: Ref", "t__0: Ref", "t__1: Ref"], "create_stack")


def push(bound=True, post="+1", do_fold_nodes=True, read_after_fold=False, isolated=False):
    s, v, n = "v_s__0", "v_value__1", "v_n__2"
    body = [f"{s} := p_s__0", f"{v} := p_value__1"] + unfold(PS, s)
    body += ["t__0 := " + F_MALLOC_N + "()", live_use("t__0"), f"{n} := t__0", live_use(n)] + abort_if_null(n)
    body += [f"assert {n} != null"] + read_ptr("t__1", s, 0)
    body += [ptr_use("t__1", "node"), f"t__2 := {L(n, 0)}", f"assert !((perm(t__2.{VP}) != write) || (perm(t__2.{DP}) != write))",
             f"t__2.{VP} := t__1", f"t__2.{DP} := true", f"assert {n} != null", f"t__3 := {L(n, 1)}",
             "assert !((perm(t__3.v_int) != write) || (perm(t__3.d_int) != write))", f"t__3.v_int := {v}", "t__3.d_int := true",
             f"assert {s} != null", ptr_use(n, "node"), f"t__4 := {L(s, 0)}", f"assert !((perm(t__4.{VP}) != write) || (perm(t__4.{DP}) != write))",
             f"t__4.{VP} := {n}", f"t__4.{DP} := true"]
    if do_fold_nodes:
        body += fold_nodes(n)
    if read_after_fold:
        body += read_int("t__5", n, 1)
    body += fold_stack(s)
    G = gv(GS, "p_s__0")
    req = [int_range("p_value__1"), shape("p_s__0", "stack"), unit(PS, "p_s__0", False)]
    if bound:
        req.append(f"{G} < {MAX}")
    if post == "gt":
        ens = [unit(PS, "p_s__0", False), f"{G} > old({G})"]
        vals = [f"assert perm({PS}(p_s__0)) > none", f"assert {G} > old({G})"]
    else:
        k = {"+1": 1, "+2": 2}[post]
        ens = [unit(PS, "p_s__0", False), f"{G} == old({G}) + {k}"]
        vals = [f"assert perm({PS}(p_s__0)) > none", f"assert {G} == old({G}) + {k}"]
    body += ret_rows("p_s__0", PS, "stack", False, GS, vals)
    body += endrows([(PS, "(x == p_s__0)"), (PN, "false")])
    return method(F_PUSH, "p_s__0: Ref, p_value__1: Int", None, "p_s__0=struct_1_stack", req, ens, body,
                  [f"{s}: Ref", f"{v}: Int", f"{n}: Ref"] + [f"t__{i}: Ref" for i in range(5)] + (["t__5: Int"] if read_after_fold else []), "stack_push")


def pop(count_req=True, do_unfold_nodes=True, post="-1"):
    s, hd, r = "v_s__0", "v_head__1", "v_result__2"
    G = gv(GS, "p_s__0")
    body = [f"{s} := p_s__0"] + unfold(PS, s) + read_ptr("t__0", s, 0)
    body += [live_use("t__0"), f"{hd} := t__0"]
    if do_unfold_nodes:
        body += unfold(PN, hd)
    body += read_int(r, hd, 1)
    body += [f"assert {s} != null"] + read_ptr("t__1", hd, 0)
    body += [ptr_use("t__1", "node"), f"t__2 := {L(s, 0)}", f"assert !((perm(t__2.{VP}) != write) || (perm(t__2.{DP}) != write))", f"t__2.{VP} := t__1", f"t__2.{DP} := true"]
    body += free_rows(hd, "node", F_FREE_N)
    body += fold_stack(s)
    body += ["res := " + r]
    pc = f"{G} == old({G}) - 1" if post == "-1" else f"{G} < old({G})"
    body += ret_rows("p_s__0", PS, "stack", False, GS, [f"assert perm({PS}(p_s__0)) > none", f"assert {pc}"])
    body += endrows([(PS, "(x == p_s__0)"), (PN, "false")])
    req = [shape("p_s__0", "stack"), unit(PS, "p_s__0", False)]
    if count_req:
        req.append(f"0 < {G}")
    ens = [int_range("res"), unit(PS, "p_s__0", False), pc]
    return method(F_POP, "p_s__0: Ref", "res: Int", "p_s__0=struct_1_stack", req, ens, body,
                  [f"{s}: Ref", f"{hd}: Ref", f"{r}: Int", "t__0: Ref", "t__1: Ref", "t__2: Ref"], "stack_pop")


def dispose_c(do_unfold_nodes=True):
    """stack.c's stack_dispose: requires stack(s) && stack_count(s) == 0"""
    s, hd = "v_s__0", "v_head__1"
    G = gv(GS, "p_s__0")
    body = [f"{s} := p_s__0"] + unfold(PS, s) + read_ptr("t__0", s, 0) + [live_use("t__0"), f"{hd} := t__0"]
    if do_unfold_nodes:
        body += unfold(PN, hd)
    body += free_rows(s, "stack", F_FREE_S)
    body += endrows([(PN, "false")])
    return method(F_DISPOSE, "p_s__0: Ref", None, "p_s__0=struct_1_stack", [shape("p_s__0", "stack"), unit(PS, "p_s__0", False), f"{G} == 0"], [], body,
                  [f"{s}: Ref", f"{hd}: Ref", "t__0: Ref"], "stack_dispose")


def stack_call(fn, s, getter_vals, lhs=None, extra=None, args=None):
    return call(fn, [(s, "stack")], [(PS, s, False, "stack")], getter_vals, lhs=lhs, extra_pre=extra, argtxt=args)


def main_c(minimal=False, no_bound=False, wrong_count=False):
    s = "v_s__0"
    G = gv(GS, s)
    body = [f"t__0 := {F_CREATE}()", live_use("t__0"), f"{s} := t__0"]
    if not minimal:
        for k in (10, 20):
            vals = [f"assert perm({PS}({s})) > none"] + ([] if no_bound else [f"assert {G} < {MAX}"]) + [f"assert ({MIN} <= {k}) && ({k} <= {MAX})"]
            body += stack_call(F_PUSH, s, vals, args=f"{s}, {k}")
        if wrong_count:
            body += [f"assert perm({PS}({s})) > none", f"assert {G} == 3"]
        for t in ("t__1", "t__2"):
            body += stack_call(F_POP, s, [f"assert perm({PS}({s})) > none", f"assert 0 < {G}"], lhs=t)
    body += stack_call(F_DISPOSE, s, [f"assert perm({PS}({s})) > none", f"assert {G} == 0"])
    body += ["res := 0"] + endrows([(PS, "false"), (PN, "false")])
    return method(F_MAIN, "", "res: Int", "", [], [int_range("res")], body, [f"{s}: Ref", "t__0: Ref", "t__1: Int", "t__2: Int"], "main")


# ----- definition checks of the contracts (item 8's f__wf: hva ghosts, fact (i), the framing rows `prior ==> G`)
def wf_stack_fn(name, params, st, getter_hv, hvq_id, rows, comment, extra_req=None, hasres=None):
    app = lambda state: f"hva_{name}__{GS}_{state}"
    pass


def wfs(push_bound=True, pop_count=True, push_post="+1", pop_post="-1", which=("create", "push", "pop", "dispose", "main")):
    o = ["@@create"]
    # create_stack
    m = F_CREATE
    post = f"hva_{m}__{GS}_post"
    o += ["// cerastes:domain-ok 0061", f"domain Hvq_{m} {{", f"  function {post}(x0: Ref): Int", "}", "",
          "// well-formedness of the contract of C/C++ function `create_stack`", f"method {m}__wf(res: Ref) // cerastes:struct-types res=struct_1_stack",
          f"  requires {shape('res', 'stack')}", f"  requires {int_range(f'{post}(res)')}", "  decreases", "{", "  assert (res != null) ==> (res == res)", "}", ""]
    o.append("@@push")
    # push
    m = F_PUSH
    pre, post = f"hva_{m}__{GS}_pre", f"hva_{m}__{GS}_post"
    prior = f"((p_s__0 != null) && ({pre}(p_s__0) < {MAX}))" if push_bound else "(p_s__0 != null)"
    rows = ["  assert (p_s__0 != null) ==> (p_s__0 == p_s__0)"] if push_bound else []
    rows += [f"  assert ({prior} && (p_s__0 != null)) ==> (p_s__0 == p_s__0)", f"  assert ({prior} && (p_s__0 != null)) ==> (p_s__0 == p_s__0)"]
    if push_post != "gt":
        k = {"+1": 1, "+2": 2}[push_post]
        rows.append(f"  assert ({prior} && (p_s__0 != null)) ==> (!((({pre}(p_s__0) + {k}) < {MIN}) || ({MAX} < ({pre}(p_s__0) + {k}))))")
    o += ["// cerastes:domain-ok 0061", f"domain Hvq_{m} {{", f"  function {pre}(x0: Ref): Int", f"  function {post}(x0: Ref): Int", "}", "",
          "// well-formedness of the contract of C/C++ function `stack_push`", f"method {m}__wf(p_s__0: Ref, p_value__1: Int) // cerastes:struct-types p_s__0=struct_1_stack",
          f"  requires {shape('p_s__0', 'stack')}", f"  requires {int_range('p_value__1')}", f"  requires {int_range(f'{pre}(p_s__0)')}", f"  requires {int_range(f'{post}(p_s__0)')}",
          "  decreases", "{"] + rows + ["}", ""]
    o.append("@@pop")
    # pop
    m = F_POP
    pre, post = f"hva_{m}__{GS}_pre", f"hva_{m}__{GS}_post"
    prior = f"((p_s__0 != null) && (0 < {pre}(p_s__0)))" if pop_count else "(p_s__0 != null)"
    rows = ["  assert (p_s__0 != null) ==> (p_s__0 == p_s__0)"] if pop_count else []
    rows += [f"  assert ({prior} && (p_s__0 != null)) ==> (p_s__0 == p_s__0)", f"  assert ({prior} && (p_s__0 != null)) ==> (p_s__0 == p_s__0)"]
    if pop_post == "-1":
        rows.append(f"  assert ({prior} && (p_s__0 != null)) ==> (!((({pre}(p_s__0) - 1) < {MIN}) || ({MAX} < ({pre}(p_s__0) - 1))))")
    o += ["// cerastes:domain-ok 0061", f"domain Hvq_{m} {{", f"  function {pre}(x0: Ref): Int", f"  function {post}(x0: Ref): Int", "}", "",
          "// well-formedness of the contract of C/C++ function `stack_pop`", f"method {m}__wf(p_s__0: Ref, res: Int) // cerastes:struct-types p_s__0=struct_1_stack",
          f"  requires {shape('p_s__0', 'stack')}", f"  requires {int_range('res')}", f"  requires {int_range(f'{pre}(p_s__0)')}", f"  requires {int_range(f'{post}(p_s__0)')}",
          "  decreases", "{"] + rows + ["}", ""]
    o.append("@@dispose")
    # dispose
    m = F_DISPOSE
    pre = f"hva_{m}__{GS}_pre"
    o += ["// cerastes:domain-ok 0061", f"domain Hvq_{m} {{", f"  function {pre}(x0: Ref): Int", "}", "",
          "// well-formedness of the contract of C/C++ function `stack_dispose`", f"method {m}__wf(p_s__0: Ref) // cerastes:struct-types p_s__0=struct_1_stack",
          f"  requires {shape('p_s__0', 'stack')}", f"  requires {int_range(f'{pre}(p_s__0)')}", "  decreases", "{", "  assert (p_s__0 != null) ==> (p_s__0 == p_s__0)", "}", ""]
    o.append("@@main")
    # main
    o += ["// well-formedness of the contract of C/C++ function `main`", f"method {F_MAIN}__wf(res: Int)", f"  requires {int_range('res')}", "  decreases", "{",
          "  // the contract has nothing that can be undefined", "}", ""]
    cur = None
    out = []
    for l in o:
        if l.startswith("@@"):
            cur = l[2:]
            continue
        if cur in which:
            out.append(l)
    return out


def header(expect, what, extra=()):
    o = [f"// expect: {e}" for e in expect]
    o.append(f"// {what}")
    o.append("// S57 hand-written fixture of record 0070's target shapes (plan .claude/plans/m4-5f2-recursive-predicates.md section 2 items 3 to 12), made from the encoder's own output for the nearest program "
             "(build/m4.5f2/s1/s57/tmpl/ops.c: stack.c's operations over cerastes_owns_block; tmpl/pred_get_inc.vpr: M4.5f1's predicate and getter form) plus hand-written 0070 additions.")
    o.append("// (hand-written spike fixture, not emitted by the tool and not checked by lint_viper.py; no `define`: every row is expanded as lowering will write it; no inhale or assume)")
    o += list(extra)
    o.append("// the memory model (decision 0032 item 5, decision 0028 item 2): one value field and one flag field per cell type, the liveness cell")
    return o


def assemble(expect, what, parts, extra=()):
    lines = header(expect, what, extra) + HEAD.rstrip("\n").split("\n") + [""]
    for p in parts:
        lines += p
    # strip trailing blank
    while lines and lines[-1] == "":
        lines.pop()
    return lines


def write(name, lines):
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, name), "w") as f:
        f.write("\n".join(lines) + "\n")
    return lines


def find_line(lines, needle, nth=1):
    """1-based line number of the nth line that contains needle (after the headers)"""
    c = 0
    for i, l in enumerate(lines):
        if needle in l:
            c += 1
            if c == nth:
                return i + 1
    raise KeyError(needle)


def after(start, needle, nth=1):
    """a locator: the nth line containing needle after the first line containing start"""
    def f(lines):
        i0 = next(i for i, l in enumerate(lines) if start in l)
        c = 0
        for i in range(i0, len(lines)):
            if needle in lines[i]:
                c += 1
                if c == nth:
                    return i + 1
        raise KeyError((start, needle))
    return f


# ----- C boolean forms as the lowering writes a comparison and `&&` (tmpl/loop1.vpr)
def cmp(a, op, b):
    return f"((({a} {op} {b}) ? 1 : 0) != 0)"


def cand(a, b):
    return f"((({a} && {b}) ? 1 : 0) != 0)"


def no_overflow(e):
    """an int operation's obligation: the value stays in the type (tmpl/loop1.vpr)"""
    return f"(!(({e} < {MIN}) || ({MAX} < {e})))"
