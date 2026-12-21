// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/old_loop_entry_given_plain.c
// Pins: 0065 item 14 (D3, audit A4 issue 1): `cerastes_forall(same, a, n + 1)` reads the entry value of `a[n]`, which no range of the function's `requires` owns, although the loop owns `*q` and the `requires` says `b == a + n` with `q` a copy of `b`: the entry `permission` row ("reads the entry value of `a[k]`, which no range of the function's `requires` owns") at the invariant; before the fix this ended in a Silicon not.wellformed (exit 3). Its positive form, the same program with `*q == *q` for the quantifier, is old_loop_entry_given_plain.c
// Rewritten in M4.6 session 9 (question 663, the owner's answer (a); decision 0037 item 12 as amended): the premise `q == a + n && owns(*q)` came from two trusted declarations, one of which, `eq(x, y)` with `r == (x == y)`, is a comparison of two inputs read as a value that the amended rule refuses (negative/reject_trusted_ptr_cmp_loop_eq.c keeps that form). The premise now comes from the function's own `requires`; the verdict, the category and the failing Viper assertion (the loop-entry row of the quantifier, same text) are unchanged, only the invariant's line moved. Close to negative/old_loop_entry_cell_atom_false_alarm.c (a cell atom with `q == a + n` and the same quantifier invariant, `permission` at the invariant): this file adds the loop owning `*q` in its own invariant
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) and il-analyst-report-7 (its C runs table), before any run in this file: one diagnostic at the marked line, both modes (the rewrite's first run on frozen/base: one `permission` at the invariant, both modes, the same assertion as the old file's)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void f([[maybe_unused]] int *a, int n, int *b)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns(*b) && b == a + n)
{
  [[maybe_unused]] int *q = b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == a + n && cerastes_owns(*q) && cerastes_forall(same, a, n + 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
