// expect: rejected cerastes-unsupported_annotation @ L36
// expect: rejected cerastes-unsupported_annotation @ L46
// expect: rejected cerastes-unsupported_annotation @ L58
// mode: c23, c++20
// twin: tests/memory/forall_offset_local.c
// Pins: record 0086 item 8, question 2243 (c): the programs of the owner's question, in positions that item 8 opened.  A quantifier over no elements from `p + 1` with a dead `p` (a loop invariant, under `||`, an ended local) and from `q + 1` after `free(q)` (an `ensures`, left of `||`), and `cerastes_strlen(s)` of a freed `s` as an argument (a `check`, under `||`): each is refused at its line
// Pre-registered from record 0086 items 6 to 8 and question 2243 (c) (test-mutator-1), before the code
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool none(int i, const int *a, int n, size_t m)
{
  return !(0 <= i && i < n) || m == 0 || a[i] == 7;
}

void consume(char *s) CERASTES_REQUIRES(cerastes_owns_string(s));

void ended_local_in_invariant(int c)
{
  int a[2] = {1, 2};
  [[maybe_unused]] int *p = NULL;
  {
    int b = 1;
    p = &b;
    (void)b;
  }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_DECREASES(2 - k)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nonneg, p + 1, 0))  // <- here
  while (k < 2) {
    k = k + 1;
  }
  (void)a[0];
  (void)c;
}

void freed_in_ensures(const int *a, int *q, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_forall(nonneg, a, 2) && cerastes_owns_block(q))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && (cerastes_forall(nonneg, q + 1, 0) || c > 0))  // <- here
{
  free(q);
  (void)a;
  (void)c;
}

int freed_string_length_in_check(char *s, int c)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) == 0)
{
  int a[2] = {1, 2};
  consume(s);
  CERASTES_CHECK(c > 0 || cerastes_forall(none, a, 2, cerastes_strlen(s)));  // <- here
  (void)c;
  return a[0];
}
