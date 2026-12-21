#!/usr/bin/env python3
# Splices the instance over the place *n (record 0076 items 13 to 16) into the emitted plain filter (c/c_plain.vpr):
# the predicate, the getter, keep, free and the allocators are cerastes's text unchanged; the atom owns(*n), the call
# rows of a cell argument and the unit/held/liveness rows are copied from the emission of c/c_atoms.c and
# c/c_caller.c; the rows of the instance read the value the cell holds (V) instead of a formal.
import os, sys

SEQ = os.environ.get("SEQ") == "1"
PLAIN = open("c/c_plain_seq.vpr" if SEQ else "c/c_plain.vpr").read().split("\n")
CALLER = open("c/c_caller.vpr").read().split("\n")

def block(start_marker):
    """The lines of the top-level item that starts with the comment line containing start_marker."""
    i = next(k for k, l in enumerate(PLAIN) if l.startswith(start_marker))
    j = i + 1
    while j < len(PLAIN) and PLAIN[j] != "" :
        j += 1
    return PLAIN[i:j]

def WF(x):
    return "((%s == null) || (((%s == loc(block_of(%s), offset_of(%s))) && (0 <= offset_of(%s))) && (offset_of(%s) <= len(block_of(%s)))))" % (x, x, x, x, x, x, x)

def SHAPE(x):
    return "(((%s != null) && (offset_of(%s) < len(block_of(%s)))) ==> ((len(member(%s, 0)) == 1) && (len(member(%s, 1)) == 1)))" % (x, x, x, x, x)

def WFS(x):
    return "%s && %s" % (WF(x), SHAPE(x))

def CV(p):
    return "%s.v_ptr_struct_0_node" % p

def CD(p):
    return "%s.d_ptr_struct_0_node" % p

def ATOM(p):
    return ("((((((((%(p)s != null) && %(wf)s) && (offset_of(%(p)s) < len(block_of(%(p)s)))) && acc(%(v)s)) && acc(%(d)s)) && %(d)s)"
            " && (%(wfs)s)) && acc(lvloc(block_of(%(p)s)).lv, amt_0))") % dict(p=p, wf=WF(p), v=CV(p), d=CD(p), wfs=WFS(CV(p)))

def UNIT(a):
    return "(acc(P_nodes__1(%s), write) && ((%s != null) ==> acc(lvloc(block_of(%s)).lv, write)))" % (a, a, a)

def COUNT(a):
    if SEQ:
        return "sq_len((%s == %s) ? pg_node_values__0(%s) : sq_empty())" % (a, a, a)
    return "((%s == %s) ? pg_nodes_count__0(%s) : 0)" % (a, a, a)

def OLDCOUNT(a):
    if SEQ:
        return "sq_len(old((%s == %s) ? pg_node_values__0(%s) : sq_empty()))" % (a, a, a)
    return "old(%s)" % COUNT(a)

NO_SEP = os.environ.get("NO_SEP") == "1"

def SEP(n):
    # record 0076 item 16: the liveness cells of the cell's block and of the pointee's, under the nullable guard
    if NO_SEP:
        return "// separation row left out"
    return "assert (%s != null) ==> (lvloc(block_of(%s)) != lvloc(block_of(%s)))" % (CV(n), CV(n), n)

def HALF(m):
    return "perm(lvloc(block_of(%s)).lv) / 2" % m

def atom_call_rows(m):
    """The rows of the atom owns(*n) at a call with the argument m (c_atoms.vpr, the call of drop)."""
    return [
        "assert %s != null" % m,
        "assert %s" % WF(m),
        "assert offset_of(%s) < len(block_of(%s))" % (m, m),
        "assert perm(%s) == write" % CV(m),
        "assert perm(%s) == write" % CD(m),
        "assert %s" % CD(m),
        "assert %s" % WFS(CV(m)),
        "assert perm(lvloc(block_of(%s)).lv) > none" % m,
        "assert none < (%s)" % HALF(m),
        "assert (%s) < write" % HALF(m),
        "assert perm(lvloc(block_of(%s)).lv) >= (%s)" % (m, HALF(m)),
    ]

def inst_call_rows(a):
    """held, non-null (none: nullable), liveness (c_plain.vpr, the call of filter)."""
    return [
        "assert %s" % WFS(a),
        "assert perm(P_nodes__1(%s)) >= write" % a,
        "assert (%s != null) ==> (perm(lvloc(block_of(%s)).lv) == write)" % (a, a),
        "assert (%s != null) ==> (perm(lvloc(block_of(%s)).lv) > none)" % (a, a),
    ]

def call_rows(m, opt):
    """A call of nodes_filter with the argument m."""
    rows = atom_call_rows(m)
    rows.append(SEP(m))
    rows += inst_call_rows(CV(m))
    rows.append("nf_%s(%s, %s)" % (opt["name"], m, HALF(m)) if False else "f_filter__2(%s, %s)" % (m, HALF(m)))
    rows.append("assert (%s != null) ==> (perm(lvloc(block_of(%s)).lv) > none)" % (CV(m), CV(m)))
    return rows

def return_rows(opt):
    """The rows of the ensures: the atom's (c_atoms.vpr) and the instance's (c_plain.vpr) over the value the cell
    holds now; ex_0 is the leak exemption's snapshot."""
    p = "p_n__0"
    v = opt.get("ret_val", CV(p))
    rows = [
        "assert %s != null" % p,
        "assert %s" % WF(p),
        "assert offset_of(%s) < len(block_of(%s))" % (p, p),
        "assert perm(%s) == write" % CV(p),
        "assert perm(%s) == write" % CD(p),
        "assert %s" % CD(p),
        "assert %s" % WFS(CV(p)),
        "assert perm(lvloc(block_of(%s)).lv) >= amt_0" % p,
        SEP(p),
        "assert %s" % WFS(v),
        "assert perm(P_nodes__1(%s)) >= write" % v,
        "assert (%s != null) ==> (perm(lvloc(block_of(%s)).lv) == write)" % (v, v),
        "assert perm(P_nodes__1(%s)) > none" % v,
        "assert true && (%s <= %s)" % (COUNT(v), OLDCOUNT(CV(p))),
        "ex_0 := %s" % v,
        "goto l_end",
    ]
    return rows

def fold_rows(x):
    """cerastes's fold of nodes(v_node__1), from the plain filter's final fold, renamed."""
    body = block("// C/C++ function `filter`")
    i = next(k for k, l in enumerate(body) if l.startswith("  assert (v_n__0 != null) ==> ((v_n__0 == null)"))
    j = next(k for k in range(i, len(body)) if body[k].strip() == "fold acc(P_nodes__1(v_n__0), write)")
    out = [l.strip().replace("v_n__0", x) for l in body[i:j + 1]]
    out.append("assert (%s != null) ==> (perm(lvloc(block_of(%s)).lv) > none)" % (x, x))
    return out

def free_rows(x):
    """cerastes's free of a node, from the plain filter's else branch, renamed."""
    body = block("// C/C++ function `filter`")
    i = next(k for k, l in enumerate(body) if "assert (!(v_n__0 == null)) ==> ((v_n__0 == null)" in l)
    j = next(k for k in range(i, len(body)) if body[k].strip() == "f_free__4(v_n__0)")
    return [l.strip().replace("v_n__0", x) for l in body[i:j + 1]]

def ind(lines, n):
    return [" " * n + l for l in lines]

def method(opt):
    V = CV("p_n__0")
    req_cell = ATOM("p_n__0")
    req = "%s && %s" % (req_cell, UNIT(V))
    if opt.get("extra_req"):
        req = "%s && %s" % (req, opt["extra_req"])
    ens = "(%s && %s) && (%s <= %s)" % (ATOM("p_n__0"), UNIT(V), COUNT(V), OLDCOUNT(V))
    head = [
        "// C/C++ function `nodes_filter` (hand-spliced: the instance over *n)",
        "method f_filter__2(p_n__0: Ref, amt_0: Perm)",
        "  requires (none < amt_0) && (amt_0 < write)",
        "  requires (p_n__0 == null) || (((p_n__0 == loc(block_of(p_n__0), offset_of(p_n__0))) && (0 <= offset_of(p_n__0))) && (offset_of(p_n__0) <= len(block_of(p_n__0))))",
        "  requires " + req,
        "  ensures " + ens,
        "  decreases " + opt.get("measure", COUNT(V)),
        "{",
    ]
    decl = ["var v_n__0: Ref", "var v_node__1: Ref", "var v_k__2: Bool", "var v_next__3: Ref", "var t__0: Ref",
            "var t__1: Bool", "var t__2: Ref", "var ex_0: Ref", "var saved_0: Ref", "v_n__0 := p_n__0"]
    body = []
    if "after_requires" in opt:
        body.append(opt["after_requires"])
    if not opt.get("no_entry") and os.environ.get("NO_ENTRY") != "1":
        body.append("assert (p_n__0.v_ptr_struct_0_node != null) ==> (lvloc(block_of(p_n__0.v_ptr_struct_0_node)) != lvloc(block_of(p_n__0)))")
    # struct node *node = *n;
    body += [
        "assert v_n__0 != null",
        "assert perm(%s) > none" % CV("v_n__0"),
        "assert %s" % CD("v_n__0"),
        "t__0 := %s" % CV("v_n__0"),
        "assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)",
        "v_node__1 := t__0",
        # CERASTES_UNFOLD(nodes(node));
        "assert perm(P_nodes__1(v_node__1)) >= write",
        "unfold acc(P_nodes__1(v_node__1), write)",
        "assert (v_node__1 != null) ==> (perm(lvloc(block_of(v_node__1)).lv) > none)",
    ]
    # keep branch
    kb = [
        "assert v_node__1 != null",
        "t__2 := loc(member(v_node__1, 0), 0)",
    ]
    if opt.get("stale_read"):
        kb.append("saved_0 := %s" % CV("t__2"))
    if opt.get("no_shorten"):
        kb = fold_rows("v_node__1") + call_rows("v_n__0", opt)
    else:
      kb += call_rows("t__2", opt)
    if "after_call_keep" in opt:
        kb.append(opt["after_call_keep"])
    if opt.get("stale_read"):
        kb.append("assert %s == saved_0" % CV("t__2"))
    if not opt.get("no_shorten"):
      kb += fold_rows("v_node__1")
    if opt.get("old_value_keep"):
        kb += ["assert !((perm(%s) != write) || (perm(%s) != write))" % (CV("v_n__0"), CD("v_n__0")),
               "%s := null" % CV("v_n__0"), "%s := true" % CD("v_n__0")]
    kb += return_rows(opt)
    # drop branch
    db = [
        "assert v_node__1 != null",
        "assert perm(loc(member(v_node__1, 0), 0).v_ptr_struct_0_node) > none",
        "assert loc(member(v_node__1, 0), 0).d_ptr_struct_0_node",
        "t__2 := loc(member(v_node__1, 0), 0).v_ptr_struct_0_node",
        "assert (t__2 != null) ==> (perm(lvloc(block_of(t__2)).lv) > none)",
        "v_next__3 := t__2",
        "assert " + WFS("v_node__1"),
    ]
    db += free_rows("v_node__1")
    if not opt.get("no_store"):
        db += [
            "assert (v_next__3 != null) ==> (!((!(perm(lvloc(block_of(v_next__3)).lv) > none)) || (!(%s))))" % WFS("v_next__3"),
            "assert v_n__0 != null",
            "assert !((perm(%s) != write) || (perm(%s) != write))" % (CV("v_n__0"), CD("v_n__0")),
            "%s := v_next__3" % CV("v_n__0"),
            "%s := true" % CD("v_n__0"),
        ]
    if opt.get("stale_read"):
        db.append("saved_0 := %s" % CV("v_n__0"))
    db += call_rows("v_n__0", opt)
    if "after_call_drop" in opt:
        db.append(opt["after_call_drop"])
    if opt.get("stale_read"):
        db.append("assert %s == saved_0" % CV("v_n__0"))
    db += return_rows(opt)

    kcond = ["assert v_node__1 != null",
             "assert perm(loc(member(v_node__1, 1), 0).v_int) > none",
             "assert loc(member(v_node__1, 1), 0).d_int",
             "assert true",
             "t__1 := f_keep__3(loc(member(v_node__1, 1), 0).v_int)",
             "v_k__2 := t__1",
             "if (v_k__2) {"]
    inner = kcond + ind(kb, 2) + ["} else {"] + ind(db, 2) + ["}"]
    # null branch
    nb = []
    if "under_null" in opt:
        nb.append(opt["under_null"])
    nb += fold_rows("v_node__1") + return_rows(opt)
    body += ["if (((v_node__1 != null) ? 1 : 0) != 0) {"] + ind(inner, 2) + ["} else {"] + ind(nb, 2) + ["}"]
    tail = [
        "assert false",
        "label l_end",
        "assert forperm t: Ref [t.tok] :: false",
        "assert perm(P_nodes__1(ex_0)) <= write",
        "assert forperm x: Ref [P_nodes__1(x)] :: x == ex_0",
    ]
    return head + ind(decl + body + tail, 2) + ["}"]

def wf():
    V = CV("p_n__0")
    return [
        "// well-formedness of the contract of C/C++ function `nodes_filter`",
        "method f_filter__2__wf(p_n__0: Ref, amt_0: Perm)",
        "  requires (none < amt_0) && (amt_0 < write)",
        "  requires (p_n__0 == null) || (((p_n__0 == loc(block_of(p_n__0), offset_of(p_n__0))) && (0 <= offset_of(p_n__0))) && (offset_of(p_n__0) <= len(block_of(p_n__0))))",
        "  decreases",
        "{",
        "  // the contract has nothing that can be undefined",
        "}",
    ]

def program(opt, extra=()):
    pre_i = next(k for k, l in enumerate(PLAIN) if l.startswith("// C/C++ function `filter`"))
    j = next(k for k in range(pre_i, len(PLAIN)) if PLAIN[k] == "}") + 1
    keep_i = pre_i
    rest = PLAIN[j:]
    # drop the plain filter's well-formedness method and its Hvq domain
    out = PLAIN[:pre_i] + method(opt) + [""]
    skip = False
    k = 0
    while k < len(rest):
        l = rest[k]
        if l.startswith("// cerastes:domain-ok") and k + 1 < len(rest) and "Hvq_f_filter__2" in rest[k + 1]:
            while k < len(rest) and rest[k] != "}":
                k += 1
            k += 1
            continue
        if l.startswith("// well-formedness of the contract of C/C++ function `filter`"):
            while k < len(rest) and rest[k] != "}":
                k += 1
            k += 1
            out += wf()
            continue
        out.append(l)
        k += 1
    out += [""] + list(extra)
    return "\n".join(out) + "\n"

if __name__ == "__main__":
    pass
