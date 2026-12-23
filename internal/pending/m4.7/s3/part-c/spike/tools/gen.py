#!/usr/bin/env python3
# Writes the spike's C programs c/<shape>[_<twin>]_fail.c: the pointer is written as `fp_t` (unsigned long long, a type
# nothing else in the programs has), the two synthesized methods as C functions of the contract type
# `typedef int step(int) requires(0 <= x && x <= 100) ensures(r, x <= r && r <= 200)`.
import os

HEAD = """#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned long long fp_t;
"""

def impls(n):
    out = []
    for i in range(1, n + 1):
        out.append("""static int f%d(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + %d)
{
  return x + %d;
}
""" % (i, i, i))
    body = "".join("  if (fp == %d) {\n    return f%d(x);\n  }\n" % (i, i) for i in range(1, n + 1))
    out.append("""int fnptr_ext_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, x <= r && r <= 200);

int fnptr_call_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(r, x <= r && r <= 200)
{
%s  return fnptr_ext_k(x, fp);
}
""" % body)
    return "\n".join(out)

progs = {}

def add(name, text, n=2):
    progs[name] = HEAD + "\n" + impls(n) + "\n" + text

# 1. a callback in a structure: automatic, a parameter (the structure owned), a global
S = "struct s {\n  fp_t cb;\n  int v;\n};\n\n"
AUTO = S + """int run_auto(void)
    CERASTES_ENSURES(r, 3 <= r && r <= 200)
{
  struct s a = {%(init)s, 3};
  int r = 3;
  if (%(test)s) {
    r = fnptr_call_k(a.v, a.cb);
  }
  CERASTES_CHECK(%(check)s);
  return r;
}
"""
add("auto", AUTO % dict(init="1", test="a.cb != 0", check="3 <= r && r <= 200"))
add("auto_nonnull_fail", AUTO % dict(init="0", test="a.v == 3", check="3 <= r && r <= 200"))
add("auto_value_fail", AUTO % dict(init="1", test="a.cb != 0", check="r == 4"))

PARAM = S + """int run(struct s *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->v && s->v <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*s) && 0 <= r && r <= 200)
{
  int r = 0;
  if (%(test)s) {
    r = fnptr_call_k(s->v, s->cb);
  }
  return r;
}
"""
add("param", PARAM % dict(test="s->cb != 0"))
add("param_nonnull_fail", PARAM % dict(test="s->v != 0"))

GLOBS = S + """struct s gs = {%(init)s, 3};
struct s gz = {0, 3};

int main(void)
{
  int r = 3;
  if (gs.cb != 0) {
    r = fnptr_call_k(gs.v, gs.cb);
  }
  CERASTES_CHECK(3 <= r && r <= 200);
  CERASTES_CHECK(%(check)s);
  %(extra)s
  (void)r;
  return 0;
}
"""
add("gstruct", GLOBS % dict(init="1", check="gs.cb == 1 && gz.cb == 0", extra="r = fnptr_call_k(gs.v, gs.cb);"))
add("gstruct_zero_fail", GLOBS % dict(init="1", check="gs.cb == 1", extra="r = fnptr_call_k(gz.v, gz.cb);"))
add("gstruct_value_fail", GLOBS % dict(init="1", check="gs.cb == 2", extra=""))

HEAPM = S + """int run_malloc(void)
    CERASTES_ENSURES(r, 1 <= r && r <= 200)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    abort();
  }
  p->v = 1;
  %(early)s
  p->cb = %(val)s;
  int r = 1;
  if (%(test)s) {
    r = fnptr_call_k(p->v, p->cb);
  }
  free(p);
  return r;
}
"""
add("malloc", HEAPM % dict(early="", val="2", test="p->cb != 0"))
add("malloc_uninit_fail", HEAPM % dict(early="int z = 0;\n  if (p->cb != 0) {\n    z = 1;\n  }\n  (void)z;", val="2", test="p->cb != 0"))
add("malloc_nonnull_fail", HEAPM % dict(early="", val="0", test="p->v == 1"))

HEAPC = S + """int run_calloc(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  struct s *p = (struct s *)calloc(1, sizeof(struct s));
  if (p == NULL) {
    abort();
  }
  CERASTES_CHECK(%(zero)s);
  int r = 0;
  if (%(test)s) {
    r = fnptr_call_k(p->v, p->cb);
  }
  p->cb = 1;
  r = fnptr_call_k(p->v, p->cb);
  free(p);
  return r;
}
"""
add("calloc", HEAPC % dict(zero="p->cb == 0", test="p->cb != 0"))
add("calloc_nonnull_fail", HEAPC % dict(zero="p->cb == 0", test="p->v == 0"))
add("calloc_zero_fail", HEAPC % dict(zero="p->cb != 0", test="p->cb != 0"))

UNI = """int run_uninit(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  struct s a;
  a.v = 1;
  %(early)s
  int r = 0;
  if (a.cb != 0) {
    r = fnptr_call_k(a.v, a.cb);
  }
  return r;
}
"""
add("member_uninit", S + UNI % dict(early="a.cb = 1;"))
add("member_uninit_fail", S + UNI % dict(early=""))

# 2. global scalars: a known initializer, a zero, one of external linkage main does not know
GLOB = """static fp_t g = %(init)s;
fp_t e;
fp_t e2 = 2;

int use(void)
    CERASTES_REQUIRES(cerastes_reads(g) && g != 0)
    CERASTES_ENSURES(r, cerastes_reads(g) && 1 <= r && r <= 200)
{
  return fnptr_call_k(1, g);
}

int main(void)
{
  int r = fnptr_call_k(1, g);
  CERASTES_CHECK(1 <= r && r <= 200);
  CERASTES_CHECK(g == 1);
  r = use();
  r = fnptr_call_k(1, e2);
  if (e != 0) {
    r = fnptr_call_k(1, e);
  }
  %(extra)s
  (void)r;
  return 0;
}
"""
add("global", GLOB % dict(init="1", extra=""))
add("global_zero_fail", GLOB % dict(init="0", extra=""))
add("global_extern_unknown_fail", GLOB % dict(init="1", extra="r = fnptr_call_k(1, e);"))
add("global_value_fail", GLOB % dict(init="1", extra="CERASTES_CHECK(r == 2);"))

# 3. a static local
STAT = """static int run(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  static fp_t h;
  %(set)s
  int r = fnptr_call_k(x, h);
  return r;
}

static int run2(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
  static fp_t h = 2;
  int r = 0;
  if (h != 0) {
    r = fnptr_call_k(x, h);
  }
  return r;
}

int main(void)
{
  int r = run(1);
  r = run2(1);
  r = run(2);
  (void)r;
  return 0;
}
"""
add("static", STAT % dict(set="if (h == 0) {\n    h = 1;\n  }"))
add("static_nonnull_fail", STAT % dict(set="if (x == 0) {\n    h = 1;\n  }"))

# 4. a pointer to a pointer, the address-taken local
PP = """int apply(fp_t *pp, int x)
    CERASTES_REQUIRES(cerastes_reads(*pp) && %(req)s && 0 <= x && x <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*pp) && x <= r && r <= 200)
{
  return fnptr_call_k(x, *pp);
}

void set_cb(fp_t *pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == 1)
{
  *pp = 1;
}

int main(void)
{
  fp_t f = 0;
  %(set)s
  int r = apply(&f, 1);
  CERASTES_CHECK(1 <= r && r <= 200);
  CERASTES_CHECK(f == 1);
  (void)r;
  return 0;
}
"""
add("pp", PP % dict(req="*pp != 0", set="set_cb(&f);"))
add("pp_callee_nonnull_fail", PP % dict(req="x >= 0", set="set_cb(&f);"))
add("pp_caller_null_fail", PP % dict(req="*pp != 0", set="CERASTES_CHECK(f == 0);"))
add("pp_value_fail", PP % dict(req="*pp != 0", set="set_cb(&f);\n  CERASTES_CHECK(f == 2);"))

# 5. structure copy and assignment
COPY = S + """int copy(struct s *p, struct s *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*q) && 0 <= p->v && p->v <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_owns(*q) && q->cb == p->cb && 0 <= r && r <= 200)
{
  struct s b = *p;
  *q = *p;
  CERASTES_CHECK(b.cb == p->cb);
  int r = 0;
  if (%(test)s) {
    r = fnptr_call_k(b.v, b.cb);
    r = fnptr_call_k(q->v, q->cb);
  }
  return r;
}

int main(void)
{
  struct s a = {1, 3};
  struct s c;
  c = a;
  CERASTES_CHECK(c.cb == 1);
  int r = fnptr_call_k(c.v, c.cb);
  r = copy(&a, &c);
  CERASTES_CHECK(%(check)s);
  (void)r;
  return 0;
}
"""
add("copy", COPY % dict(test="b.cb != 0", check="c.cb == 1"))
add("copy_nonnull_fail", COPY % dict(test="b.v != 0", check="c.cb == 1"))
add("copy_value_fail", COPY % dict(test="b.cb != 0", check="c.cb == 2"))

# 6. a callback that takes an object pointer and owns it (a contract type with atoms)
BUMP = """static void inc_p(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
  *p = *p + 1;
}

void fnptr_ext_b(int *p, fp_t fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 200);

void fnptr_call_b(int *p, fp_t fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 200)
{
  if (fp == 101) {
    inc_p(p);
    return;
  }
  fnptr_ext_b(p, fp);
}

struct t {
  fp_t cb;
  int *data;
};

void fire(struct t *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_owns(*s->data) && 0 <= *s->data && *s->data <= 100)
    CERASTES_ENSURES(cerastes_owns(*s) && s->data == cerastes_old(s->data) && cerastes_owns(*s->data) && 0 <= *s->data && *s->data <= 200)
{
  if (%(test)s) {
    fnptr_call_b(s->data, s->cb);
  }
}

int main(void)
{
  int d = 4;
  struct t s = {101, &d};
  fire(&s);
  CERASTES_CHECK(%(check)s);
  return 0;
}
"""
add("atoms", BUMP % dict(test="s->cb != 0", check="d <= 200"))
add("atoms_nonnull_fail", BUMP % dict(test="s->data != NULL", check="d <= 200"))
add("atoms_value_fail", BUMP % dict(test="s->cb != 0", check="d == 5"))

# 7. a user predicate over a structure with such a member (the value clause `h->cb != 0` is spliced in by edit.py)
PRED = """struct holder {
  fp_t cb;
  int v;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE int holder_v(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->v);
}

struct holder *mk(fp_t cb)
    CERASTES_REQUIRES(%(mkreq)s)
    CERASTES_ENSURES(r, holder(r) && holder_v(r) == 1)
{
  struct holder *p = (struct holder *)%(alloc)s;
  if (p == NULL) {
    abort();
  }
  %(store)s
  p->v = 1;
  CERASTES_FOLD(holder(p));
  return p;
}

int fire(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h) && holder_v(h) == cerastes_old_value(holder_v(h)) && 7 <= r && r <= 200)
{
  CERASTES_UNFOLD(holder(h));
  int r = fnptr_call_k(7, h->cb);
  CERASTES_FOLD(holder(h));
  return r;
}

void destroy(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  free(h);
}

int main(void)
{
  struct holder *h = mk(1);
  int r = fire(h);
  CERASTES_CHECK(7 <= r && r <= 200);
  CERASTES_CHECK(holder_v(h) == 1);
  r = fire(h);
  destroy(h);
  (void)r;
  return 0;
}
"""
M = "malloc(sizeof(struct holder))"
add("pred", PRED % dict(mkreq="cb != 0", alloc=M, store="p->cb = cb;"))
add("pred_noclause_fail", PRED % dict(mkreq="cb != 0", alloc=M, store="p->cb = cb;"))
add("pred_fold_null_fail", PRED % dict(mkreq="true", alloc=M, store="p->cb = cb;"))
add("pred_fold_calloc_fail", PRED % dict(mkreq="cb != 0", alloc="calloc(1, sizeof(struct holder))", store=""))
add("pred_fold_uninit_fail", PRED % dict(mkreq="cb != 0", alloc=M, store=""))
add("pred_value_fail", PRED.replace("CERASTES_CHECK(holder_v(h) == 1);", "CERASTES_CHECK(holder_v(h) == 2);") % dict(mkreq="cb != 0", alloc=M, store="p->cb = cb;"))
add("pred_caller_null_fail", PRED.replace("struct holder *h = mk(1);", "struct holder *h = mk(0);") % dict(mkreq="cb != 0", alloc=M, store="p->cb = cb;"))

# 8. const tables of 2, 8 and 16 functions: at a literal, at a symbolic index, in a loop; a local one
def table(n, elems, extra_at, bound, test, check="5 <= r && r <= 200", local=False):
    init = ", ".join(str(e) for e in elems)
    g = "" if local else "static const fp_t tab[%d] = {%s};\n\n" % (n, init)
    l = "  const fp_t tab[%d] = {%s};\n" % (n, init) if local else ""
    return g + """int at_lit(void)
    CERASTES_ENSURES(r, 5 <= r && r <= 200)
{
%(l)s  int r = fnptr_call_k(5, tab[%(lit)s]);
  CERASTES_CHECK(%(check)s);
  return r;
}

int at_sym(int i)
    CERASTES_REQUIRES(0 <= i && i %(bound)s)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
%(l)s  int r = 5;
  %(test)s
    r = fnptr_call_k(5, tab[i]);
  }
  return r;
}

int in_loop(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 200)
{
%(l)s  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= %(n)d && 0 <= r && r <= 200)
  CERASTES_DECREASES(%(n)d - i)
  while (i < %(n)d) {
    r = fnptr_call_k(i, tab[i]);
    i++;
  }
  return r;
}
""" % dict(l=l, lit=extra_at, check=check, bound=bound, test=test, n=n)

for n in (2, 8, 16):
    full = list(range(1, n + 1))
    hole = list(full)
    hole[n // 2] = 0
    add("tab%d" % n, table(n, full, n - 1, "< %d" % n, "{"), n)
    add("tab%d_hole_fail" % n, table(n, hole, 0, "< %d" % n, "{").split("int in_loop")[0], n)
    add("tab%d_hole_tested" % n, table(n, hole, 0, "< %d" % n, "if (tab[i] != 0) {").split("int in_loop")[0], n)
    add("tab%d_bound_fail" % n, table(n, full, 0, "<= %d" % n, "{").split("int in_loop")[0], n)
add("tab2_value_fail", table(2, [1, 2], 0, "< 2", "{", check="r == 7"), 2)
add("tab16_value_fail", table(16, list(range(1, 17)), 0, "< 16", "{", check="r == 7"), 16)
add("tab2_local", table(2, [1, 2], 1, "< 2", "{", local=True), 2)
add("tab8_local", table(8, list(range(1, 9)), 7, "< 8", "{", local=True), 8)
add("tab16_local", table(16, list(range(1, 17)), 15, "< 16", "{", local=True), 16)
add("tab8_local_hole_fail", table(8, [1, 2, 3, 4, 0, 6, 7, 8], 0, "< 8", "{", local=True).split("int in_loop")[0], 8)

# 9. a mutable table with the quantifier
def mut(elems, req, mainextra="", n=8):
    init = ", ".join(str(e) for e in elems)
    return """static fp_t tab[%(n)d] = {%(init)s};

CERASTES_PURE bool nonnull_at(int k, const fp_t *t, int n)
{
  return !(0 <= k && k < n) || t[k] != 0;
}

int at_sym(const fp_t *t, int i)
    CERASTES_REQUIRES(0 <= i && i < %(n)d && cerastes_reads_range(t, %(n)d)%(req)s)
    CERASTES_ENSURES(r, cerastes_reads_range(t, %(n)d) && 5 <= r && r <= 200)
{
  return fnptr_call_k(5, t[i]);
}

int main(void)
{
  int r = at_sym(tab, 0);
  r = at_sym(tab, %(last)d);
  %(extra)s
  r = at_sym(tab, 3);
  (void)r;
  return 0;
}
""" % dict(n=n, init=init, req=req, extra=mainextra, last=n - 1)

Q = " && cerastes_forall(nonnull_at, t, %d)"
add("mut8", mut(range(1, 9), Q % 8), 8)
add("mut8_noquant_fail", mut(range(1, 9), ""), 8)
add("mut8_hole_fail", mut([1, 2, 3, 4, 0, 6, 7, 8], Q % 8), 8)
add("mut8_written_null_fail", mut(range(1, 9), Q % 8, "tab[2] = 0;"), 8)
add("mut8_written", mut(range(1, 9), Q % 8, "tab[2] = 1;"), 8)
add("mut16", mut(range(1, 17), Q % 16, n=16), 16)
add("mut16_hole_fail", mut([1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 12, 13, 14, 15, 16], Q % 16, n=16), 16)

# 10. a contract that says the member is not null, so the callee calls without a test
REQ = S + """void set_up(struct s *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->cb != 0 && s->v == 3)
{
  s->cb = 1;
  s->v = 3;
}

int fire(struct s *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->cb != 0 && 0 <= s->v && s->v <= 100)
    CERASTES_ENSURES(r, cerastes_owns(*s) && 0 <= r && r <= 200)
{
  return fnptr_call_k(s->v, s->cb);
}

int main(void)
{
  struct s a = {0, 3};
  %(set)s
  int r = fire(&a);
  CERASTES_CHECK(0 <= r && r <= 200);
  (void)r;
  return 0;
}
"""
add("contract_member", REQ % dict(set="set_up(&a);"))
add("contract_member_fail", REQ % dict(set=""))

os.makedirs("c", exist_ok=True)
for name, text in progs.items():
    open("c/%s.c" % name, "w").write(text)
print(len(progs))
