# The twins of the byref spike: each is the positive with one change.
import importlib, os, sys
import cgen

def caller_block(name):
    lines = cgen.CALLER
    i = next(k for k, l in enumerate(lines) if l.startswith("method %s(" % name))
    j = next(k for k in range(i, len(lines)) if lines[k] == "}")
    return lines[i:j + 1]

def stack_pred():
    lines = cgen.CALLER
    i = next(k for k, l in enumerate(lines) if l.startswith("predicate P_stack__4("))
    j = next(k for k in range(i, len(lines)) if lines[k] == "}")
    return ["// C/C++ predicate `stack` (cerastes's text)"] + lines[i:j + 1]

def stack_filter(after_call=None):
    """cerastes's stack_filter with filter(s->head) replaced by the call of nodes_filter(&s->head)."""
    m = caller_block("f_stack_filter__3")
    a = next(k for k, l in enumerate(m) if l.startswith("  t__0 := loc(member(v_s__0, 0), 0).v_ptr_struct_0_node"))
    b = next(k for k, l in enumerate(m) if l.startswith("  t__2.d_ptr_struct_0_node := true"))
    mid = ["t__0 := loc(member(v_s__0, 0), 0)"] + cgen.call_rows("t__0", {})
    if after_call:
        mid.append(after_call)
    head = [l for l in m[:a] if l != "  assert perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none" and l != "  assert loc(member(v_s__0, 0), 0).d_ptr_struct_0_node"]
    out = head + cgen.ind(mid, 2) + m[b + 1:]
    out = [l.replace("var t__0: Ref", "var t__0: Ref") for l in out]
    return ["// C/C++ function `stack_filter` (cerastes's text; its call replaced by the call on &s->head)"] + out

def self_cell(extra_requires=None):
    """cerastes's self_cell (node->next = node), whose call of drop(&node->next) is replaced by the call of
    nodes_filter(&node->next) with the instance's rows."""
    m = caller_block("f_self_cell__6")
    a = next(k for k, l in enumerate(m) if l.startswith("  assert (v_node__0 != null) && (offset_of"))
    b = next(k for k, l in enumerate(m) if l.startswith("  f_drop__5("))
    mid = ["assert v_node__0 != null", "t__3 := loc(member(v_node__0, 0), 0)"] + cgen.call_rows("t__3", {})
    out = m[:a] + cgen.ind(mid, 2) + m[b + 1:]
    k = next(k for k, l in enumerate(out) if l == "  var t__2: Ref")
    out.insert(k + 1, "  var t__3: Ref")
    return ["// C/C++ function `self_cell` (cerastes's text; the call replaced)"] + out

def self_held():
    """A state no program reaches, to exercise the separation row: a caller that holds the cell node->next and, folded,
    the list at its value node."""
    q = "q"
    req = ["method caller_self_held(q: Ref, node: Ref)",
           "  requires node != null && node == loc(block_of(node), offset_of(node)) && offset_of(node) == 0 && len(block_of(node)) == 1",
           "  requires len(member(node, 0)) == 1 && len(member(node, 1)) == 1 && q == loc(member(node, 0), 0)",
           "  requires lvloc(block_of(node)) == loc(block_of(node), (-2))",
           "  requires acc(q.v_ptr_struct_0_node) && acc(q.d_ptr_struct_0_node) && q.d_ptr_struct_0_node && q.v_ptr_struct_0_node == node",
           "  requires acc(P_nodes__1(node), write) && acc(lvloc(block_of(node)).lv, write)",
           "  decreases",
           "{"]
    body = cgen.call_rows(q, {})
    return ["// a hand-written caller with an impossible-in-C state"] + req + cgen.ind(body, 2) + ["}"]

VARIANTS = {
    "byref": {"extra": []},
    "byref_noentry": {"no_entry": True},
    "byref_stack": {"extra": "stack"},
    "byref_stack_false": {"extra": "stack_false"},
    "false_requires": {"after_requires": "assert false"},
    "false_null": {"under_null": "assert false"},
    "false_call_keep": {"after_call_keep": "assert false"},
    "false_call_drop": {"after_call_drop": "assert false"},
    "stale_read": {"stale_read": True},
    "old_value_keep": {"old_value_keep": True},
    "old_value_drop": {"no_store": True},
    "no_shorten": {"no_shorten": True},
    "self_cell": {"extra": "self_cell"},
    "self_held": {"extra": "self_held"},
}

def make(name):
    v = VARIANTS[name]
    opt = dict(v, name=name)
    extra = []
    kind = v.get("extra")
    if kind in ("stack", "stack_false"):
        extra = stack_pred() + [""] + stack_filter("assert false" if kind == "stack_false" else None)
    elif kind == "self_cell":
        lines = cgen.CALLER
        decls = []
        for n in ("f_malloc__9", "f_abort__10"):
            i = next(k for k, l in enumerate(lines) if l.startswith("method %s(" % n))
            j = next(k for k in range(i, len(lines)) if lines[k] == "")
            decls += lines[i - 1:j] + [""]
        extra = stack_pred() + [""] + decls + self_cell()
    elif kind == "self_held":
        extra = self_held()
    if "extra" in opt:
        del opt["extra"]
    text = cgen.program(opt, extra)
    return text

if __name__ == "__main__":
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    for n in VARIANTS:
        open(os.path.join(out, n + ".vpr"), "w").write(make(n))
    print(len(VARIANTS))
