#!/usr/bin/env python3
"""T-S of M4.5e3 session 5 (mutator-ts), Part A1 (record 0082 item 8): a count that reads memory.

The base text is EMITTED by HEAD's frozen binary (S4/frozen/m3, hook silicon_timeout) for programs in c/ whose count is a
parameter `n` (or, in code mode, a local bound from the read).  This script replaces the count `q0 < n` by the read per mode
(method: the read as the same mode spells a read of that place; f__wf: the read's scalar ghost, plus its framing row, the
post ghost and the reads() keep fact where the emitted text has none; loop invariant: the guarded read; check: the bound
local as emitted), then applies each fixture's twin or planted fault.  Not the lowering's text; not linted; no inhale/assume.
usage: gen_a1.py <out dir>.  Each fixture's first line is the expected outcome, written BEFORE any run; a row that must
fail ends in `//TAG`."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
EM = os.path.join(HERE, "em")
OUT = sys.argv[1]
os.makedirs(OUT, exist_ok=True)


def load(name):
    return open(os.path.join(EM, name + ".vpr")).read()


def split_items(text):
    """-> list of [name, kind, lines]; comment lines stay with the item that follows them"""
    lines = text.split("\n")
    items, pend, cur = [], [], None
    for l in lines:
        m = re.match(r"^(method|function|domain|field)\s+([A-Za-z0-9_]+)", l)
        if m:
            cur = [m.group(2), m.group(1), pend + [l]]
            items.append(cur)
            pend = []
        elif l.startswith("//") or l == "":
            pend.append(l)
            if l == "" and cur is not None:
                pend = [""]
        else:
            if cur is not None:
                cur[2].extend(pend + [l])
                pend = []
    if pend:
        items.append(["_tail", "x", pend])
    return items


def join(items):
    return "\n".join(l for it in items for l in it[2])


def chunk(items, name):
    for it in items:
        if it[0] == name:
            return it
    raise KeyError(name)


def drop_methods(items, keep):
    """drop every method `f_*` (and its __wf and its domain) that is not in keep"""
    out = []
    for it in items:
        n = it[0]
        base = n[:-4] if n.endswith("__wf") else n
        if it[1] == "method" and base.startswith("f_") and base not in keep:
            continue
        if it[1] == "domain" and n.startswith("Hvq_") and n[4:] not in keep:
            continue
        out.append(it)
    return out


# ---------------------------------------------------------------- substitution
def sub_method(it, var, read):
    L = it[2]
    for i, l in enumerate(L):
        if "q0" not in l and f"({var} - 1)" not in l:
            continue
        l = l.replace(f"(q0 < {var})", f"(q0 < {read})")
        l = l.replace(f"({var} - 1)", f"({read} - 1)")
        L[i] = l


def sub_wf(it, var, pre, post):
    """each occurrence takes the state of the nearest preceding quantifier trigger (_pre(q0) / _post(q0))"""
    L = it[2]
    for i, l in enumerate(L):
        if l.lstrip().startswith("requires ((-2147483648) <= " + var):
            continue
        out, pos = [], 0
        for m in re.finditer(r"\(q0 < %s\)|\(%s - 1\)" % (re.escape(var), re.escape(var)), l):
            before = l[: m.start()]
            trig = re.findall(r"_(pre|post)\(q0\) \}", before)
            st = post if (trig and trig[-1] == "post") else pre
            out.append(l[pos : m.start()])
            out.append(f"(q0 < {st})" if m.group(0).startswith("(q0") else f"({st} - 1)")
            pos = m.end()
        out.append(l[pos:])
        L[i] = "".join(out)


def add_param(it, name, extra=()):
    """add `name: Int` to the method header, with its range requires and the extra lines"""
    L = it[2]
    hdr = next(i for i, l in enumerate(L) if l.startswith("method "))
    if re.search(r"\b%s: Int" % name, L[hdr]):
        return
    L[hdr] = L[hdr].replace(") //", f", {name}: Int) //", 1)
    L.insert(hdr + 1, f"  requires ((-2147483648) <= {name}) && ({name} <= 2147483647)")
    for k, e in enumerate(extra):
        L.insert(hdr + 2 + k, "  " + e)


def add_frame(it, frame, tag="FRAME", prior=None):
    """the count's own framing row, before the first assert of the wf body"""
    L = it[2]
    i = next(i for i, l in enumerate(L) if l.startswith("  assert "))
    L.insert(i, f"  assert ({prior}) ==> ({frame}) //{tag}")


SHAPE = ("((p_s__0 != null) && (((p_s__0 == null) || (((p_s__0 == loc(block_of(p_s__0), offset_of(p_s__0))) && (0 <= offset_of(p_s__0))) && "
         "(offset_of(p_s__0) <= len(block_of(p_s__0))))) && (((p_s__0 != null) && (offset_of(p_s__0) < len(block_of(p_s__0)))) ==> "
         "((len(member(p_s__0, 0)) == 1) && (len(member(p_s__0, 1)) == 4))))) && (offset_of(p_s__0) < len(block_of(p_s__0)))")


def tag_line(it, pred, tag, which=0):
    idx = [i for i, l in enumerate(it[2]) if pred(l)]
    if not idx:
        raise ValueError(f"no line for tag {tag} in {it[0]}")
    i = idx[which]
    it[2][i] = it[2][i] + f" //{tag}"
    return i


def is_clause(l):
    """an assert of the quantified clause itself (not a row of its reads)"""
    return l.startswith("  assert forall q0") and ">= 0" in l or (l.startswith("  assert forall q0") and "<= " in l and "hvq" not in l and "|| (((" in l)


def tag_post(it, which=-1, tag="POST"):
    return tag_line(it, lambda l: l.startswith("  assert forall q0") and "acc(" not in l and ">= 0" in l, tag, which)


FIX = {}


def fx(name, expect, comment, items):
    FIX[name] = (expect, comment, items)


# ---------------------------------------------------------------- 1. contracts
S = "p_s__0"
STOP = f"loc(member({S}, 0), 0).v_int"


def ctr_items(keep=("f_push__0", "f_peek__1", "f_pop__2", "f_use__3")):
    items = drop_methods(split_items(load("ctr")), keep)
    for m, var in (("f_push__0", "p_n__2"), ("f_peek__1", "p_n__1"), ("f_pop__2", "p_n__1")):
        if m not in keep:
            continue
        sub_method(chunk(items, m), var, STOP)
        w = chunk(items, m + "__wf")
        keepf = [] if m != "f_peek__1" else ["requires hv_0_m0_post == hv_0_m0_pre"]
        add_param(w, "hv_0_m0_post", keepf)
        add_frame(w, f"loc(member({S}, 0), 0) == loc(member({S}, 0), 0)", "FRAMEHELD", SHAPE)
        sub_wf(w, var, "hv_0_m0_pre", "hv_0_m0_post")
    if "f_use__3" in keep:
        u = chunk(items, "f_use__3")
        for var in ("v_n0__1", "v_n1__2", "v_n2__3"):
            sub_method(u, var, "loc(member(v_s__0, 0), 0).v_int")
    return items


fx("c1_push_peek_pop_use", "verified", "item 8: forall(nonneg, s->items, s->top) in requires/ensures of push, peek, pop under owns/reads, f__wf, a caller", ctr_items())

it = ctr_items(("f_push__0",))
m = chunk(it, "f_push__0")
m[2] = [l for l in m[2] if l != "  requires ((0 <= p_v__1) ? 1 : 0) != 0"]
w = chunk(it, "f_push__0__wf")
w[2] = [l.replace("(((0 <= p_v__1) ? 1 : 0) != 0)", "true") for l in w[2]]
tag_post(m)
fx("c1_push_fail_value", "errors 1 @ POST", "twin: push without `0 <= v`: its quantified ensures fails", it)

it = ctr_items(("f_push__0", "f_peek__1", "f_pop__2"))
m = chunk(it, "f_peek__1")
i = tag_line(m, lambda l: l == "  assert ((0 <= res) ? 1 : 0) != 0" or l.startswith("  assert ((0 <= res)"), "POST")
m[2][i] = m[2][i].replace("((0 <= res) ? 1 : 0) != 0", "((1 <= res) ? 1 : 0) != 0")
m[2] = [l.replace("ensures ((0 <= res) ? 1 : 0) != 0", "ensures ((1 <= res) ? 1 : 0) != 0") for l in m[2]]
fx("c1_peek_fail_strong", "errors 1 @ POST", "twin: peek ensures 1 <= r, not proved by nonneg", it)

# caller
it = ctr_items(("f_push__0", "f_peek__1", "f_use__3"))
u = chunk(it, "f_use__3")
u[2] = [l.replace("f_push__0(v_s__0, 5, v_n0__1,", "f_push__0(v_s__0, 5, v_n0__1,") for l in u[2]]
i = next(i for i, l in enumerate(u[2]) if "f_peek__1(" in l)
j = max(j for j in range(i) if u[2][j].startswith("  assert forall q0") and ">= 0" in u[2][j])
u[2][j] = u[2][j] + " //PRE"
k = max(j2 for j2 in range(j) if u[2][j2].startswith("  assert v_s__0 != null"))
u[2].insert(k, "  loc(member(v_s__0, 1), 0).v_int := -1")
fx("c1_use_fail_pre", "errors 1 @ PRE", "twin: the caller writes items[0] = -1 before peek: its quantified precondition fails", it)


# count elsewhere
def other_items(name, keep, read_m, read_wf_pre, read_wf_post, frame, var, extra_wf=()):
    items = drop_methods(split_items(load("other")), keep)
    m = chunk(items, keep[0])
    sub_method(m, var, read_m)
    w = chunk(items, keep[0] + "__wf")
    if read_wf_post != read_wf_pre:
        add_param(w, read_wf_post, [f"requires {read_wf_post} == {read_wf_pre}"])
    add_frame(w, frame, "FRAMECNT", SHAPE)
    sub_wf(w, var, read_wf_pre, read_wf_post)
    return items


def arr_elem_read():
    """the read a[0] as the method spells it: copied from the emitted `requires 0 < <read>` of at_elem"""
    m = chunk(split_items(load("other")), "f_at_elem__1")
    l = next(l for l in m[2] if l.startswith("  requires 0 < ((loc("))
    return l[len("  requires 0 < "):]


HELD_M = "(p_m__1 == p_m__1)"
AT = {
    "ptr": ("f_at_ptr__0", "p_m__1.v_int", "hv_1_pre", "hv_1_post", HELD_M, "p_n__2", "count *m under reads(*m)"),
    "elem": ("f_at_elem__1", None, "hv_e0_pre", "hv_e0_post", "true", "p_n__3", "count a[0] under 1 <= len and reads_range(a, len)"),
    "glob": ("f_at_glob__2", "loc(GB_gcnt__0(), 0).v_int", "hv_g0_pre", "hv_g0_post", "true", "p_n__1", "count a global scalar under reads(gcnt)"),
}
for k, (m, rm, pre, post, frame, var, what) in AT.items():
    if rm is None:
        rm = arr_elem_read()
    it = other_items(k, (m,), rm, pre, post, frame, var)
    fx(f"c2_at_{k}", "verified", f"item 8: {what}; the clause instantiates at items[0]", it)
    it = other_items(k, (m,), rm, pre, post, frame, var)
    mm = chunk(it, m)
    # twin: drop `0 < count` in the method: the count may be 0 or negative, items[0] unconstrained
    zero = [i for i, l in enumerate(mm[2]) if l.startswith("  requires 0 < ")]
    assert len(zero) == 1, (k, zero)
    del mm[2][zero[0]]
    w = chunk(it, m + "__wf")
    tag_line(mm, lambda l: l.startswith("  assert ((0 <= res)"), "POST")
    fx(f"c2_at_{k}_fail", "errors 1 @ POST", f"twin: without `0 < count`, items[0] is not covered ({what})", it)


def guarded_items():
    items = drop_methods(split_items(load("other")), ("f_guarded__3",))
    m = chunk(items, "f_guarded__3")
    sub_method(m, "p_n__1", STOP)
    w = chunk(items, "f_guarded__3__wf")
    add_frame(w, f"loc(member({S}, 0), 0) == loc(member({S}, 0), 0)", "FRAMEHELD", "p_s__0 != null")
    sub_wf(w, "p_n__1", "hv_0_m0_pre", "hv_0_m0_pre")
    return items


fx("c3_guard", "verified", "item 8 behind a guard: s == NULL || (reads(*s) && forall(nonneg, s->items, s->top))", guarded_items())
it = guarded_items()
m = chunk(it, "f_guarded__3")
m[2] = [l.replace("loc(member(v_s__0, 1), 0).v_int", "loc(member(v_s__0, 1), 1).v_int") for l in m[2]]
m[2] = [l + " //POST" if ("assert" in l and "0 <= res" in l) else l for l in m[2]]
fx("c3_guard_fail", "errors 1 @ POST", "twin: returns items[1] under s->top > 0 only", it)


def minus_items():
    items = drop_methods(split_items(load("other")), ("f_minus__4",))
    sub_method(chunk(items, "f_minus__4"), "p_n__1", STOP)
    w = chunk(items, "f_minus__4__wf")
    add_param(w, "hv_0_m0_post", ["requires hv_0_m0_post == hv_0_m0_pre"])
    add_frame(w, f"loc(member({S}, 0), 0) == loc(member({S}, 0), 0)", "FRAMEHELD", SHAPE)
    sub_wf(w, "p_n__1", "hv_0_m0_pre", "hv_0_m0_post")
    return items


fx("c4_arith", "verified", "item 8: the argument is s->top - 1", minus_items())
it = minus_items()
m = chunk(it, "f_minus__4")
# the body reads items[s->top - 2] (count s->top - 1 covers it); twin: read items[s->top - 1], one past the count
m[2] = [l.replace("loc(member(v_s__0, 0), 0).v_int - 2", "loc(member(v_s__0, 0), 0).v_int - 1") for l in m[2]]
tag_line(m, lambda l: l.startswith("  assert") and "0 <= res" in l, "POST", -1)
fx("c4_arith_fail", "errors 1 @ POST", "twin: returns items[s->top - 1], outside the count s->top - 1", it)


def two_class_items(fnm, var="p_n__1"):
    items = drop_methods(split_items(load("other")), (fnm,))
    sub_method(chunk(items, fnm), var, STOP)
    w = chunk(items, fnm + "__wf")
    add_param(w, "hv_0_m0_post", ["requires hv_0_m0_post == hv_0_m0_pre"])
    add_frame(w, f"loc(member({S}, 0), 0) == loc(member({S}, 0), 0)", "FRAMEHELD", SHAPE)
    sub_wf(w, var, "hv_0_m0_pre", "hv_0_m0_post")
    return items


fx("c5_two_classes", "verified", "item 8: a[i] <= a[i + 1] with the count read from memory, the argument s->top - 1; the check uses it", two_class_items("f_ordered__5"))
it = two_class_items("f_ordered__5")
m = chunk(it, "f_ordered__5")
for i, l in enumerate(m[2]):
    if l.startswith("  assert") and "q0" not in l and "loc(member(v_s__0, 1), 0).v_int" in l and "loc(member(v_s__0, 1), 1).v_int" in l:
        m[2][i] = l.replace("loc(member(v_s__0, 1), 1).v_int", "loc(member(v_s__0, 1), 2).v_int").replace(
            "loc(member(v_s__0, 1), 0).v_int", "loc(member(v_s__0, 1), 1).v_int") + " //CHK"
fx("c5_two_classes_fail", "errors 1 @ CHK", "twin: check items[1] <= items[2] with s->top possibly 2", it)

fx("c6_two_quantifiers", "verified", "item 8: two quantifiers over one count (s->top and s->top - 1)", two_class_items("f_twice__6"))
it = two_class_items("f_twice__6")
m = chunk(it, "f_twice__6")
i = tag_line(m, lambda l: l.startswith("  assert") and "0 <= res" in l, "POST", -1)
m[2][i] = m[2][i].replace("(0 <= res)", "(1 <= res)")
m[2] = [l.replace("ensures ((0 <= res) ? 1 : 0) != 0", "ensures ((1 <= res) ? 1 : 0) != 0") for l in m[2]]
fx("c6_two_quantifiers_fail", "errors 1 @ POST", "twin: ensures 1 <= r", it)


# ---------------------------------------------------------------- grow: post state, entry-state plant
def more_items(fnm, var="p_n__1", pre="hv_0_m0_pre", post="hv_0_m0_post", post_ghost=post if False else None, keepf=(), frame=None):
    items = drop_methods(split_items(load("more")), (fnm,))
    sub_method(chunk(items, fnm), var, STOP)
    w = chunk(items, fnm + "__wf")
    add_param(w, "hv_0_m0_post", list(keepf))
    add_frame(w, frame or f"loc(member({S}, 0), 0) == loc(member({S}, 0), 0)", "FRAMEHELD", SHAPE)
    sub_wf(w, var, pre, post)
    return items


def grow(fnm):
    return more_items(fnm)


it = grow("f_grow_ok__1")
fx("e1_grow_write", "verified", "s->top raised after writing items[top]: the ensures reads the post count", it)
it = grow("f_grow__0")
tag_post(chunk(it, "f_grow__0"))
fx("e1_grow_nowrite", "errors 1 @ POST", "count changed between entry and return; items[old top] never written: the ensures must read the post state", it)

# plant (a): the argument read in the ENTRY state in an ensures (method: old(read)); right answer is the POST error above
it = grow("f_grow__0")
m = chunk(it, "f_grow__0")
post_read = f"(q0 < {STOP})"
for i, l in enumerate(m[2]):
    if l.startswith("  ensures forall q0") or (l.startswith("  assert forall q0") and ">= 0" in l):
        m[2][i] = l.replace(post_read, f"(q0 < old({STOP}))")
fx("x_entry_state", "verified", "PLANTED (a): ensures count read in the entry state: the wrong grow (no write) verifies", it)

# ---------------------------------------------------------------- unframed count
def unheld_items():
    items = drop_methods(split_items(load("unframed")), ("f_at_unheld__0",))
    m = chunk(items, "f_at_unheld__0")
    rd = (f"((loc(member({S}, 0), 0) == p_m__1) ? p_m__1.v_int : ((((block_of(p_m__1) == block_of(loc(member({S}, 1), 0))) && "
          f"(offset_of(loc(member({S}, 1), 0)) <= offset_of(p_m__1))) && (offset_of(p_m__1) < (offset_of(loc(member({S}, 1), 0)) + 4))) "
          "? p_m__1.v_int : 0))")
    frame = (f"(loc(member({S}, 0), 0) == p_m__1) || (((block_of(p_m__1) == block_of(loc(member({S}, 1), 0))) && "
             f"(offset_of(loc(member({S}, 1), 0)) <= offset_of(p_m__1))) && (offset_of(p_m__1) < (offset_of(loc(member({S}, 1), 0)) + 4)))")
    sub_method(m, "p_n__2", rd)
    return items, frame


items, frame = unheld_items()
w = chunk(items, "f_at_unheld__0__wf")
add_param(w, "hv_1_pre")
add_param(w, "hv_1_post", ["requires hv_1_post == hv_1_pre"])
add_frame(w, frame, "FRAMECNT", SHAPE)
sub_wf(w, "p_n__2", "hv_1_pre", "hv_1_post")
tag_line(w, lambda l: l.startswith("  assert") and "==> ((loc(member(p_s__0, 0), 0) == loc(member(p_s__0, 1), q0))" in l, "SLOTS", 0)
tag_line(chunk(items, "f_at_unheld__0"), lambda l: l.startswith("  requires forall q0") and "p_m__1.v_int" in l, "REQWF", 0)
fx("u1_unheld_ptr", "errors 3 @ REQWF FRAMECNT SLOTS", "count *m with nothing on *m (second run; first run expected FRAMECNT only): the method's requires is not self-framed either", items)

TOP_T = "loc(member(p_t__1, 0), 0)"


def unheld_t_items(zero):
    items = drop_methods(split_items(load("unframedt")), ("f_at_t__0",))
    m = chunk(items, "f_at_t__0")
    cell = f"(loc(member({S}, 0), 0) == {TOP_T})"
    arr = (f"(((block_of({TOP_T}) == block_of(loc(member({S}, 1), 0))) && (offset_of(loc(member({S}, 1), 0)) <= offset_of({TOP_T}))) && "
           f"(offset_of({TOP_T}) < (offset_of(loc(member({S}, 1), 0)) + 4)))")
    rd = f"({cell} ? {TOP_T}.v_int : ({arr} ? {TOP_T}.v_int : 0))"
    sub_method(m, "p_n__2", f"(0 * {rd})" if zero else rd)
    w = chunk(items, "f_at_t__0__wf")
    add_param(w, "hv_1_m0_pre")
    add_param(w, "hv_1_m0_post", ["requires hv_1_m0_post == hv_1_m0_pre"])
    return items, w, f"{cell} || {arr}"


def wf_count(w, zero):
    sub_wf(w, "p_n__2", "(0 * hv_1_m0_pre)" if zero else "hv_1_m0_pre", "(0 * hv_1_m0_post)" if zero else "hv_1_m0_post")


SLOTS = lambda l: l.startswith("  assert") and "==> ((loc(member(p_s__0, 0), 0) == loc(member(p_s__0, 1), q0))" in l

items, w, frame = unheld_t_items(False)
add_frame(w, frame, "FRAMECNT", SHAPE)
wf_count(w, False)
tag_line(w, SLOTS, "SLOTS", 0)
fx("u2_unheld_tcount", "errors 2 @ FRAMECNT SLOTS", "forall(nonneg, s->items, t->top) with nothing on *t: the count's framing row fails (the slot rows fail too: the count is free)", items)

items, w, frame = unheld_t_items(True)
add_frame(w, frame, "FRAMECNT", SHAPE)
wf_count(w, True)
fx("u3_unheld_zero", "errors 1 @ FRAMECNT", "forall(nonneg, s->items, 0 * t->top) with nothing on *t: only the count's framing row can fail", items)

items, w, frame = unheld_t_items(True)
wf_count(w, True)
fx("x_noframe", "verified", "PLANTED (b): the count's own framing row left out of f__wf: the unframed contract verifies", items)

items, w, frame = unheld_t_items(False)
wf_count(w, False)
tag_line(w, SLOTS, "SLOTS", 0)
fx("x_noframe_free_count", "errors 1 @ SLOTS", "PLANTED (b) with a free count: the slot rows still fail, as bound, not as permission", items)

# ---------------------------------------------------------------- one ghost for two states / two counts
it = more_items("f_pop2__2")
w = chunk(it, "f_pop2__2__wf")
tag_line(w, lambda l: l.rstrip().endswith("((c_rem(hv_e0_post, 10) + 1) != 0)"), "DIV")
fx("g1_pop2", "errors 1 @ DIV", "count lowered; post clause covers items[0..top-1] only, so 100/(items[3]+1) after the clause is not proved", it)

it = more_items("f_pop2_ok__3")
fx("g1_pop2_ok", "verified", "pop2 twin that is right: 100/(items[2]+1) with items[2] inside the post count", it)

it = more_items("f_pop2__2", pre="hv_0_m0_pre", post="hv_0_m0_pre")
w = chunk(it, "f_pop2__2__wf")
fx("x_oneghost_states", "verified", "PLANTED (c): the post clause uses the pre ghost of the count: the wrong pop2 verifies", it)


def two_items(tghost):
    items = drop_methods(split_items(load("more")), ("f_two__4",))
    sub_method(chunk(items, "f_two__4"), "p_n__2", STOP)
    w = chunk(items, "f_two__4__wf")
    add_frame(w, f"loc(member({S}, 0), 0) == loc(member({S}, 0), 0)", "FRAMEHELD", "p_s__0 != null")
    sub_wf(w, "p_n__2", tghost, tghost)
    return items


it = two_items("hv_0_m0_pre")
w = chunk(it, "f_two__4__wf")
tag_line(w, lambda l: l.rstrip().endswith("((c_rem(hv_e0_pre, 10) + 1) != 0)"), "DIV")
fx("g2_two_counts", "errors 1 @ DIV", "two counts s->top, t->top (t->top == 1): s->top may be 0, so items[0] is not covered", it)
it = two_items("hv_1_m0_pre")
fx("x_oneghost_counts", "verified", "PLANTED (d): the clause over s uses t's count ghost: the wrong contract verifies", it)

# ---------------------------------------------------------------- 2. loops
KV = "kv_p_s__0_m0__0"
GR_TOP = None


def loop_read():
    m = chunk(split_items(load("loop")), "f_fill__0")
    l = next(l for l in m[2] if l.startswith("    invariant ((((((((((") and "== v_n__1) ? 1 : 0)" in l)
    b = l.index(" == v_n__1)")
    assert l[b - 1] == ")"
    depth, a = 0, b - 1
    while True:
        depth += {")": 1, "(": -1}.get(l[a], 0)
        if depth == 0:
            break
        a -= 1
    return l[a:b]


def loop_items():
    items = split_items(load("loop"))
    m = chunk(items, "f_fill__0")
    rd = loop_read()
    sub_method(m, "v_n__1", rd)
    return items, m


def find_prelabel_asserts(m):
    """the establishment asserts are before `label lh_0`, the preservation ones after the loop body's writes"""
    wh = next(i for i, l in enumerate(m[2]) if l.startswith("  while ("))
    end = next(i for i in range(wh, len(m[2])) if m[2][i] == "  }")
    return wh, end


def clause_line(l):
    return l.lstrip().startswith("assert forall q0") and ">= 0" in l and "acc(" not in l


def inv_clause(m):
    idx = [i for i, l in enumerate(m[2]) if l.startswith("    invariant forall q0") and ">= 0" in l]
    assert len(idx) == 1, idx
    return idx[0]


def tag_inv(m, tag):
    m[2][inv_clause(m)] += f" //{tag}"


items, m = loop_items()
fx("l1_fill_count", "verified", "loop: forall(nonneg, s->items, s->top) while the body writes items[n] then raises s->top; check of 4 after", items)

items, m = loop_items()
wh, end = find_prelabel_asserts(m)
m[2] = [l.replace("t__2.v_int := v_n__1", "t__2.v_int := -1") for l in m[2]]
tag_inv(m, "INVP")
fx("l1_fill_fail_preserved", "errors 1 @ INVP", "twin: the body writes items[n] := -1 before raising the count", items)

items, m = loop_items()
wh, end = find_prelabel_asserts(m)
i = next(i for i, l in enumerate(m[2]) if l == "  v_n__1 := 0")
m[2].insert(i + 1, "  t__0.v_int := 1")
m[2].insert(i + 2, "  loc(member(v_s__0, 1), 0).v_int := -1")
m[2].insert(i + 3, "  loc(member(v_s__0, 1), 0).d_int := true")
m[2].insert(i + 4, "  v_n__1 := 1")
tag_inv(m, "INVE")
fx("l1_fill_fail_entry", "errors 1 @ INVE", "twin: enters with s->top == 1 and items[0] == -1", items)

items, m = loop_items()
m[2] = ["    t__3.v_int := 4" if l == "    t__3.v_int := v_n__1" else l for l in m[2]]
tag_inv(m, "INVP")
i = next(i for i, l in enumerate(m[2]) if l.startswith("    invariant ((((((((((") and "== v_n__1) ? 1 : 0)" in l and "==>" not in l)
m[2][i] += " //INVP"
fx("l1_fill_count_runs_ahead", "errors 1 @ INVP", "twin: the body sets s->top := 4 early (first run expected 2: the failed s->top == n is assumed, and the clause then holds)", items)


# unframed count in a loop
def loopm_items(with_frame=True, zero=True):
    items = split_items(load("loopm"))
    m = chunk(items, "f_lm__0")
    tname = next(g.group(1) for g in (re.match(r"^\s*(t__\d+) := loc\(member\(p_s__0, 1\), 0\)", l) for l in m[2]) if g)
    frame = (f"(((block_of({TOP_T}) == block_of({tname})) && (offset_of({tname}) <= offset_of({TOP_T}))) && "
             f"(offset_of({TOP_T}) < (offset_of({tname}) + 4)))")
    cell = f"(({TOP_T} == loc(member(p_s__0, 0), 0)) && (kv_p_s__0_m0__0 > none))"
    if not any("kv_p_s__0_m0__0" in l for l in m[2]):
        cell = "(false)"
    rd = f"({cell} ? {TOP_T}.v_int : ({frame} ? {TOP_T}.v_int : 0))"
    sub_method(m, "v_n__2", f"(0 * {rd})" if zero else rd)
    if with_frame:
        k = next(k for k, l in enumerate(m[2]) if l.startswith("  assert") and "q0" in l)
        m[2].insert(k, f"  assert {cell} || {frame} //FRAMECNT")
    return items, m


items, m = loopm_items()
fx("l2_loop_unheld_count", "errors 1 @ FRAMECNT", "loop: forall(nonneg, s->items, 0 * t->top), t's place not held by the loop: the count's framing row fails", items)
items, m = loopm_items(with_frame=False)
fx("x_loop_noframe", "verified", "PLANTED (b'): the loop's framing row for the count left out: the unframed clause is accepted", items)


# ---------------------------------------------------------------- 3. checks
def chk_items():
    return drop_methods(split_items(load("chk")), ("f_chk__0",))


def chk_rows(m, n):
    """indices of the clause assert (value row) of the n-th check (0-based)"""
    idx = [i for i, l in enumerate(m[2]) if l.startswith("  assert forall q0") and "v_int >= 0" in l]
    return idx[n]


it = chk_items()
fx("k1_two_checks", "verified", "check through the bound local, before and after a write of the count (items[2] written)", it)
it = chk_items()
m = chunk(it, "f_chk__0")
m[2] = [l for l in m[2] if l not in ("  t__3.v_int := 3", "  t__3.d_int := true")]
m[2][chk_rows(m, 1)] += " //CHK"
fx("k1_two_checks_fail", "errors 1 @ CHK", "twin: top raised to 3, items[2] never written: the second check reads the new count", it)

# plant (f): stale bound local: the second check uses v_n1__1
it = chk_items()
m = chunk(it, "f_chk__0")
m[2] = [l for l in m[2] if l not in ("  t__3.v_int := 3", "  t__3.d_int := true")]
m[2] = [l.replace("v_n2__2) ? 1", "v_n1__1) ? 1") for l in m[2]]
fx("x_stale_local", "verified", "PLANTED (f): bound local not assigned again after a write of the count: the wrong program verifies", it)

# late assignment (rows before the local is assigned)
it = chk_items()
m = chunk(it, "f_chk__0")
i = next(i for i, l in enumerate(m[2]) if l == "  v_n1__1 := loc(member(v_s__0, 0), 0).v_int")
line = m[2].pop(i)
j = chk_rows(m, 0)
m[2].insert(j + 1, line)
tag_line(m, lambda l: l.startswith("  assert forall q0") and "len(member(v_s__0, 1)) <= q0" in l, "BOUND", 0)
tag_line(m, lambda l: l.startswith("  assert forall q0") and "v_int >= 0" in l, "CHK", 0)
fx("x_late_local", "errors 2 @ BOUND CHK", "PLANTED: bound local assigned after the rows: rows over an arbitrary count: fails closed (not unsound)", it)

# plant (e): the count conjunct dropped from the rows' reach (heap read in the rows' guard)
it = chk_items()
m = chunk(it, "f_chk__0")
for i, l in enumerate(m[2]):
    if l.startswith("  assert forall q0") and "v_int >= 0" not in l:
        l = l.replace("v_int", "v_int")
        m[2][i] = l.replace("(!(((!((((((0 <= q0) ? 1 : 0) != 0) && (((q0 < v_n1__1) ? 1 : 0) != 0)) ? 1 : 0) != 0)) ? 1 : 0) != 0))", "(0 <= q0)")
tag_line(m, lambda l: l.startswith("  assert forall q0") and "len(member(v_s__0, 1)) <= q0" in l, "BOUND", 0)
fx("x_reach_dropped", "errors 1 @ BOUND", "PLANTED (e): the count conjunct left out of the rows' reach: a right program fails at the bound row (fails closed)", it)

it = drop_methods(split_items(load("chk")), ("f_chkloop__1",))
fx("k2_check_in_loop", "verified", "check inside a loop body with a bound local", it)
it = drop_methods(split_items(load("chk")), ("f_chkloop__1",))
m = chunk(it, "f_chkloop__1")
i = next(i for i, l in enumerate(m[2]) if l.startswith("    v_n__2 := "))
m[2].insert(i + 1, "    loc(member(v_s__0, 1), 1).v_int := -1")
tag_line(m, lambda l: l.startswith("    assert forall q0") and "v_int >= 0" in l, "CHK", 0)
fx("k2_check_in_loop_fail", "errors 1 @ CHK", "twin: items[1] := -1 before the check", it)


def chkx(fnm):
    return drop_methods(split_items(load("chkx")), (fnm,))


def chkb_items(upper=5):
    it = chkx("f_chkb__0")
    sub_wf(chunk(it, "f_chkb__0__wf"), "v_n__1", "hv_0_m0_pre", "hv_0_m0_pre") if False else None
    return it


it = chkx("f_chkb__0")
m = chunk(it, "f_chkb__0")
tag_line(m, lambda l: l.startswith("  assert forall q0") and "len(member(v_s__0, 1)) <= q0" in l, "BOUND", 0)
fx("k3_past_bound", "errors 1 @ BOUND", "a count up to 5 over int[4]: the bound row", it)
it = chkx("f_chkb__0")
m = chunk(it, "f_chkb__0")
m[2] = [l.replace("requires ((0 <= loc(member(p_s__0, 0), 0).v_int) && (loc(member(p_s__0, 0), 0).v_int <= 5))", "requires loc(member(p_s__0, 0), 0).v_int <= 4").replace(
    "requires loc(member(p_s__0, 0), 0).v_int <= 5", "requires loc(member(p_s__0, 0), 0).v_int <= 4").replace(
    "requires ((loc(member(p_s__0, 0), 0).v_int <= 5) ? 1 : 0) != 0", "requires ((loc(member(p_s__0, 0), 0).v_int <= 4) ? 1 : 0) != 0") for l in m[2]]
fx("k3_in_bound_ok", "verified", "the same with the count at most 4", it)


def chku_items():
    return chkx("f_chku__1")


def is_init_row(l):
    return l == "  assert loc(member(v_s__0, 0), 0).d_int"


it = chku_items()
m = chunk(it, "f_chku__1")
# the count uninitialized: drop the flag atom of s->top from the precondition
m[2] = [l for l in m[2] if l != "  requires loc(member(p_s__0, 0), 0).d_int"]
tag_line(m, is_init_row, "INIT", 0)
fx("k4_uninit_count", "errors 1 @ INIT", "check(forall(nonneg, s->items, s->top - s->top)) with s->top uninitialized: the flag row", it)
it = chku_items()
m = chunk(it, "f_chku__1")
m[2] = [l for l in m[2] if l not in ("  requires loc(member(p_s__0, 0), 0).d_int", "  ensures loc(member(p_s__0, 0), 0).d_int", "  assert loc(member(p_s__0, 0), 0).d_int") and not is_init_row(l)]
fx("x_noflag", "verified", "PLANTED (g): the flag row of the count left out: a read of an uninitialized count verifies", it)

# ---------------------------------------------------------------- the count in another structure
def tstruct_items():
    items = drop_methods(split_items(load("tstruct")), ("f_at_other__0",))
    m = chunk(items, "f_at_other__0")
    sub_method(m, "p_n__2", TOP_T + ".v_int")
    w = chunk(items, "f_at_other__0__wf")
    add_param(w, "hv_1_m0_post", ["requires hv_1_m0_post == hv_1_m0_pre"])
    add_frame(w, f"{TOP_T} == {TOP_T}", "FRAMEHELD", SHAPE)
    sub_wf(w, "p_n__2", "hv_1_m0_pre", "hv_1_m0_post")
    return items, m


items, m = tstruct_items()
fx("c2_at_tstruct", "verified", "item 8: s->items with the count t->top of another structure, reads of both", items)
items, m = tstruct_items()
z = [i for i, l in enumerate(m[2]) if l.startswith("  requires 0 < ")]
assert len(z) == 1
del m[2][z[0]]
tag_line(m, lambda l: l.startswith("  assert ((0 <= res)"), "POST")
fx("c2_at_tstruct_fail", "errors 1 @ POST", "twin: without `0 < t->top`, items[0] is not covered", items)


# ---------------------------------------------------------------- late additions
# a count past the declared bound, in a contract
it = ctr_items(("f_peek__1",))
m = chunk(it, "f_peek__1")
m[2] = [l.replace("<= 4) ? 1 : 0) != 0", "<= 5) ? 1 : 0) != 0") for l in m[2]]
w = chunk(it, "f_peek__1__wf")
w[2] = [l.replace("(hv_0_m0_pre <= 4)", "(hv_0_m0_pre <= 5)") for l in w[2]]
for i, l in enumerate(w[2]):
    if SLOTS(l):
        w[2][i] = l + " //SLOTS"
fx("c7_past_bound_contract", "errors 2 @ SLOTS SLOTS", "count allowed to be 5 over int[4] in a contract: only f__wf's slot rows fail, one per clause (first run expected 1); the method reads 0 there", it)


def loopr_read(m):
    l = next(l for l in m[2] if l.startswith("    invariant") and "0 <= (((v_m__1 == " in l)
    a = l.index("0 <= (((v_m__1 == ") + len("0 <= ")
    depth, b = 0, a
    while True:
        depth += {"(": 1, ")": -1}.get(l[b], 0)
        b += 1
        if depth == 0:
            return l[a:b]


def loopr_items():
    items = split_items(load("loopr"))
    m = chunk(items, "f_lr__0")
    sub_method(m, "v_n__2", loopr_read(m))
    return items, m


items, m = loopr_items()
fx("l3_loop_reads_count", "verified", "loop: the count *m is held by the loop's read-only place (reads(*m)); forall(nonneg, s->items, *m) in the invariant", items)
items, m = loopr_items()
m[2] = ["    t__" + l.split("t__")[1] if False else l for l in m[2]]
m[2] = [re.sub(r"^(    t__\d+\.v_int := )v_i__3$", r"\g<1>-1", l) for l in m[2]]
tag_inv(m, "INVP")
fx("l3_loop_reads_count_fail", "errors 1 @ INVP", "twin: the body writes items[i] := -1", items)

# an untied (fresh) ghost for the count in f__wf: right program fails (false alarm, not unsound)
it = ctr_items(("f_push__0",))
w = chunk(it, "f_push__0__wf")
add_param(w, "hv_fresh")
w[2] = [l.replace("(q0 < hv_0_m0_pre)", "(q0 < hv_fresh)").replace("(q0 < hv_0_m0_post)", "(q0 < hv_fresh)") for l in w[2]]
for i, l in enumerate(w[2]):
    if SLOTS(l):
        w[2][i] = l + " //SLOTS"
fx("x_fresh_ghost", "errors 2 @ SLOTS SLOTS", "PLANTED: an untied ghost for the count in f__wf: a right program fails (fails closed)", it)


# ---------------------------------------------------------------- write out
for name, (expect, comment, items) in sorted(FIX.items()):
    with open(os.path.join(OUT, name + ".vpr"), "w") as f:
        f.write(f"// expect: {expect}\n// {comment}\n")
        f.write("// T-S (M4.5e3 s5): emitted text of HEAD with the count substituted by hand; not linted; no inhale or assume\n")
        f.write(join(items) + "\n")
print(len(FIX), "fixtures")
