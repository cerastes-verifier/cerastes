# Variants of the spike's C programs; each replacement must match exactly once.
import sys
def sub(s, old, new, count=1):
    n = s.count(old)
    assert n == count, (old, n)
    return s.replace(old, new)

def write(name, s, head):
    open(name, "w").write("// " + head + "\n" + s)

A = open("a_int.c").read()
write("a_int_weak_ens.c", sub(A, "CERASTES_ENSURES(r, r == x + 1)", "CERASTES_ENSURES(r, r >= 0)"),
      "Twin: f_inc promises less than the type. Fails: the dispatcher's ensures in branch 1.")
write("a_int_strong_req.c", sub(A, "CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_ENSURES(r, r == x * 2)", "CERASTES_REQUIRES(0 <= x && x <= 50)\n    CERASTES_ENSURES(r, r == x * 2)"),
      "Twin: f_dbl requires more than the type gives. Fails: the dispatcher's call in branch 2.")
write("a_int_no_nonnull.c", sub(A, "    CERASTES_REQUIRES(fp != 0)\n    CERASTES_REQUIRES(0 <= x && x <= 100)", "    CERASTES_REQUIRES(0 <= x && x <= 100)"),
      "Twin: the caller does not say p != 0. Fails: the call's fp != 0 row.")
write("a_int_false_caller.c", sub(A, "  return fnptr_call_k(x, fp);\n}", "  int r = fnptr_call_k(x, fp);\n  CERASTES_CHECK(false);\n  return r;\n}"),
      "Twin: assert false after the call in the caller. Fails: that check.")
write("a_int_false_entry.c", sub(A, "{\n  if (fp == 1) {", "{\n  CERASTES_CHECK(false);\n  if (fp == 1) {"),
      "Twin: assert false at the dispatcher's entry. Fails: that check.")
write("a_int_false_b1.c", sub(A, "  if (fp == 1) {\n", "  if (fp == 1) {\n    CERASTES_CHECK(false);\n"),
      "Twin: assert false in branch 1. Fails: that check.")
write("a_int_false_b2.c", sub(A, "  if (fp == 2) {\n", "  if (fp == 2) {\n    CERASTES_CHECK(false);\n"),
      "Twin: assert false in branch 2. Fails: that check.")
write("a_int_false_ext.c", sub(A, "  return fnptr_ext_k(x, fp);", "  CERASTES_CHECK(false);\n  return fnptr_ext_k(x, fp);"),
      "Twin: assert false before the trusted method. Fails: that check.")
write("a_int_false_after_ext.c", sub(A, "  return fnptr_ext_k(x, fp);", "  int e = fnptr_ext_k(x, fp);\n  CERASTES_CHECK(false);\n  return e;"),
      "Twin: assert false after the trusted method (its ensures is not vacuous). Fails: that check.")

P = open("a_ptr.c").read()
write("a_ptr_weak_ens.c", sub(P, "CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)", "CERASTES_ENSURES(cerastes_owns(*p))"),
      "Twin: f_inc promises less than K2. Fails: the dispatcher's ensures in branch 1 (the value).")
write("a_ptr_drops_atom.c", sub(P, "CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)", ""),
      "Twin: f_set does not give the cell back. Fails: the dispatcher's return rows in branch 2 (permission).")
write("a_ptr_strong_req.c", sub(P, "void f_set(int *p)\n    CERASTES_REQUIRES(cerastes_owns(*p))", "void f_set(int *p)\n    CERASTES_REQUIRES(cerastes_owns(*p) && *p <= 50)"),
      "Twin: f_set requires more than K2 gives. Fails: the dispatcher's call in branch 2.")
write("a_ptr_needs_perm.c", sub(P, "int f_abs(int *p)\n    CERASTES_REQUIRES(cerastes_reads(*p))\n    CERASTES_ENSURES(r, cerastes_reads(*p) && r >= *p)", "int f_abs(int *p)\n    CERASTES_REQUIRES(cerastes_owns(*p))\n    CERASTES_ENSURES(r, cerastes_owns(*p) && r >= *p)"),
      "Twin: f_abs needs write permission; K3 gives reads. Fails: the dispatcher's call in branch 4 (permission).")
write("a_ptr_leak.c", sub(P, "void f_free(int *p)\n    CERASTES_REQUIRES(cerastes_owns_block(p))\n{\n  free(p);\n}", "void f_free(int *p)\n    CERASTES_REQUIRES(cerastes_owns_block(p))\n    CERASTES_ENSURES(cerastes_owns_block(p))\n{\n}"),
      "Twin: the implementer gives the block back; K4 consumes it. Fails: the dispatcher's leak row in branch 5.")
write("a_ptr_no_nonnull.c", sub(P, "    CERASTES_REQUIRES(fp != 0)\n    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)\n    CERASTES_ENSURES(cerastes_owns(*p) && *p <= 200)", "    CERASTES_REQUIRES(cerastes_owns(*p) && *p == 5)\n    CERASTES_ENSURES(cerastes_owns(*p) && *p <= 200)"),
      "Twin: caller2 does not say p != 0. Fails: the call's fp != 0 row.")
write("a_ptr_value_lost.c", sub(P, "  fnptr_call_k2(p, fp);\n}", "  fnptr_call_k2(p, fp);\n  CERASTES_CHECK(*p == 5);\n}"),
      "Twin: the cell's value after the call is only what K2 says. Fails: that check.")
# assert false after each call, at each dispatcher's entry and in each branch
i = 0
for anchor, repl, label in [
    ("  fnptr_call_k2(p, fp);\n}", "  fnptr_call_k2(p, fp);\n  CERASTES_CHECK(false);\n}", "k2_caller"),
    ("  return fnptr_call_k3(p, fp);\n}", "  int r = fnptr_call_k3(p, fp);\n  CERASTES_CHECK(false);\n  return r;\n}", "k3_caller"),
    ("  fnptr_call_k4(q, fp);\n}", "  fnptr_call_k4(q, fp);\n  CERASTES_CHECK(false);\n}", "k4_caller"),
    ("{\n  if (fp == 1) {\n    f_inc(p);", "{\n  CERASTES_CHECK(false);\n  if (fp == 1) {\n    f_inc(p);", "k2_entry"),
    ("    f_inc(p);\n    return;", "    f_inc(p);\n    CERASTES_CHECK(false);\n    return;", "k2_b1"),
    ("    f_set(p);\n    return;", "    f_set(p);\n    CERASTES_CHECK(false);\n    return;", "k2_b2"),
    ("  fnptr_ext_k2(p, fp);\n}", "  fnptr_ext_k2(p, fp);\n  CERASTES_CHECK(false);\n}", "k2_ext"),
    ("  if (fp == 3) {\n", "  if (fp == 3) {\n    CERASTES_CHECK(false);\n", "k3_b1"),
    ("  if (fp == 4) {\n", "  if (fp == 4) {\n    CERASTES_CHECK(false);\n", "k3_b2"),
    ("  return fnptr_ext_k3(p, fp);", "  CERASTES_CHECK(false);\n  return fnptr_ext_k3(p, fp);", "k3_ext"),
    ("    f_free(p);\n    return;", "    f_free(p);\n    CERASTES_CHECK(false);\n    return;", "k4_b1"),
    ("  fnptr_ext_k4(p, fp);\n}", "  fnptr_ext_k4(p, fp);\n  CERASTES_CHECK(false);\n}", "k4_ext"),
]:
    write("a_ptr_false_%s.c" % label, sub(P, anchor, repl), "Twin: assert false (%s). Fails: that check." % label)

T = open("a_target.c").read()
# the same program with the atom of n carried by the trusted method, the dispatcher and g (the record's rule), written
# with a file-scope static and explicit atoms (the emitted form of an implicit atom)
G = sub(T, "  static int n;\n", "")
G = sub(G, "int get_hook(void) CERASTES_REQUIRES(true);\n", "int get_hook(void) CERASTES_REQUIRES(true);\n\nstatic int n;\n")
G = sub(G, "    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_ENSURES(r, x <= r && r <= 200);", "    CERASTES_REQUIRES(cerastes_owns(n))\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_ENSURES(r, cerastes_owns(n) && x <= r && r <= 200);")
G = sub(G, "    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_REQUIRES(fp != 0)\n    CERASTES_ENSURES(r, x <= r && r <= 200)\n{", "    CERASTES_REQUIRES(cerastes_owns(n))\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_REQUIRES(fp != 0)\n    CERASTES_ENSURES(r, cerastes_owns(n) && x <= r && r <= 200)\n{")
G = sub(G, "int g(int x)\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n{", "int g(int x)\n    CERASTES_REQUIRES(cerastes_owns(n))\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_ENSURES(cerastes_owns(n))\n{")
write("a_target_atom.c", G, "The record's rule: the atom of n is carried. Fails: the check (n is unknown after the call).")

D = open("a_decl.c").read()
G = sub(D, "  static int n;\n", "")
G = sub(G, "int get_hook(void) CERASTES_REQUIRES(true);\n", "int get_hook(void) CERASTES_REQUIRES(true);\n\nstatic int n;\n")
G = sub(G, "void run(int fp, int x)\n    CERASTES_REQUIRES(fp != 0);", "void run(int fp, int x)\n    CERASTES_REQUIRES(cerastes_owns(n))\n    CERASTES_REQUIRES(fp != 0)\n    CERASTES_ENSURES(cerastes_owns(n));")
G = sub(G, "int g(int x)\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n{", "int g(int x)\n    CERASTES_REQUIRES(cerastes_owns(n))\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_ENSURES(cerastes_owns(n))\n{")
write("a_decl_atom.c", G, "The record's rule for a declared-only function that takes the pointer. Fails: the check.")

# an implementer that only reads, under a type that owns: the dispatcher lends a share
X = sub(P, "void fnptr_ext_k2(int *p, int fp)", "void f_peek(int *p)\n    CERASTES_REQUIRES(cerastes_reads(*p))\n    CERASTES_ENSURES(cerastes_reads(*p))\n{\n}\n\nvoid fnptr_ext_k2(int *p, int fp)")
X = sub(X, "  fnptr_ext_k2(p, fp);\n}", "  if (fp == 7) {\n    f_peek(p);\n    return;\n  }\n  fnptr_ext_k2(p, fp);\n}")
write("a_ptr_reads_impl.c", X, "An implementer that reads, under a type that owns. Verifies.")
