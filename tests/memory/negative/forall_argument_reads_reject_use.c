// expect: rejected cerastes-unsupported_annotation @ L29
// expect: rejected cerastes-unsupported_annotation @ L37
// expect: rejected cerastes-unsupported_annotation @ L46
// expect: rejected cerastes-unsupported_annotation @ L56
// expect: rejected cerastes-unsupported_annotation @ L66
// expect: rejected cerastes-unsupported_expression @ L76
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_forms.c
// Pins: 0082 item 8 (A1), M8, one refused form per function: a memory-reading argument whose parameter the function of the quantifier uses as an index, inside an index's arithmetic (`a[k + 1]`), under cerastes_old, the first of these in a `check` and a loop invariant, and a count whose index reads memory in a contract (`a[a[0]]`, an older rule; a `check` and a loop accept it: forall_argument_reads_index.c)
// Pre-registered from record 0082 item 8 (A1), before the code: the refusals stay, at the line of the quantifier
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool le_at(int i, const int *a, int n, int k)
{
  return !(0 <= i && i < n) || a[i] <= a[k];
}

CERASTES_PURE bool shifted(int i, const int *a, int n, int k)
{
  return !(0 <= i && i < n) || a[i] <= a[k + 1];
}

CERASTES_PURE bool was_at(int i, const int *a, int n, int k)
{
  return !(0 <= i && i < n) || a[i] == cerastes_old(a[k]);
}

void index_of(const int *a, const int *k)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*k) && 0 <= *k && *k < 4 && cerastes_forall(le_at, a, 4, *k)) // <- index
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*k))
{
  (void)a;
  (void)k;
}

void arith_of(const int *a, const int *k)
    CERASTES_REQUIRES(cerastes_reads_range(a, 8) && cerastes_reads(*k) && 0 <= *k && *k < 3 && cerastes_forall(shifted, a, 4, *k)) // <- arith
    CERASTES_ENSURES(cerastes_reads_range(a, 8) && cerastes_reads(*k))
{
  (void)a;
  (void)k;
}

void under_old(const int *a, const int *k)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*k) && *k == 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*k) && cerastes_forall(was_at, a, 1, *k)) // <- old
{
  (void)a;
  (void)k;
}

void in_check(const int *a, const int *k)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*k) && 0 <= *k && *k < 4)
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*k))
{
  CERASTES_CHECK(cerastes_forall(le_at, a, 4, *k)); // <- check
  (void)a;
  (void)k;
}

void in_loop(const int *a, const int *k)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*k) && 0 <= *k && *k < 4)
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*k))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(le_at, a, i, *k)) // <- loop
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)a;
  (void)k;
}

void index_in_contract(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 8) && cerastes_forall(le_at, a, a[a[0]], 0)) // <- idxcontract
    CERASTES_ENSURES(cerastes_reads_range(a, 8))
{
  (void)a;
}
