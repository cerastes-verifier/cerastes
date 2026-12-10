// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3 and 5: the rows of `_at` and `_take` inside an array element's index (in a `requires`, an `ensures`, a `check` and a loop invariant), a pointer offset and a quantifier's trailing argument and count are proved when the sequence is long enough; the twins fail each its own position (negative/seq_row_*.c)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a8_*.c, a9_*.c, b1_forall_check.c), before any run: verifies in both modes ; corrected after its first run (question 160, test-mutator report 12): the `ensures` that reads `a[...]` must hold the footprint itself (`cerastes_reads_range(a, 3)`), else the run reports `permission` at the clause and a `postcondition` at the return; the twin negative/seq_row_index_ensures_fail.c passes unchanged
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge(int k, const int *a, int n, int lo)
{
  return !(0 <= k && k < n) || a[k] >= lo;
}

int index_in_requires(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && a[cerastes_seq_at(cerastes_seq_of(int, 0, 1), 1)] == 0)
{
  return a[0];
}

int index_in_ensures(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 3) && r == a[cerastes_seq_at(cerastes_seq_of(int, 0, 1), 0)])
{
  return a[0];
}

int index_in_check(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && a[0] == 0)
{
  CERASTES_CHECK(a[cerastes_seq_at(cerastes_seq_of(int, 0, 1), 0)] == 0);
  (void)a;
  return 0;
}

int index_in_invariant(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && a[0] == 0)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 3 && a[cerastes_seq_at(cerastes_seq_of(int, 0, 1), 0)] == 0)
  CERASTES_DECREASES(3 - k)
  while (k < 3) {
    k = k + 1;
  }
  (void)a;
  return k;
}

int index_by_length(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && a[2] == 0)
{
  CERASTES_CHECK(a[cerastes_seq_len(cerastes_seq_take(cerastes_seq_of(int, 1, 2), 2))] == 0);
  (void)a;
  return 0;
}

int pointer_offset(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && *(a + cerastes_seq_at(cerastes_seq_of(int, 0, 1), 0)) == 0)
{
  return a[0];
}

int forall_argument(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && cerastes_forall(ge, a, 3, 0))
{
  CERASTES_CHECK(cerastes_forall(ge, a, 3, cerastes_seq_at(cerastes_seq_of(int, 0, 1), 0)));
  return a[0];
}

int forall_count(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && cerastes_forall(ge, a, 3, 0))
{
  CERASTES_CHECK(cerastes_forall(ge, a, (int)cerastes_seq_len(cerastes_seq_take(cerastes_seq_of(int, 1, 2), 2)) + 1, 0));
  return a[0];
}
