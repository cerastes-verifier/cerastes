// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8, question 2243 (c): under `||` and in a `?:` arm of a loop invariant and of a `check`, a member array of a named local (`s.arr`, `s.in.arr`) stays accepted, and so does a pointer variable set to a member of a pointer's object before the clause (`q = lp->arr`), the way out for the refused `lp->arr`
// Pre-registered (test-mutator-1) from question 2243 (c) as widened by the coordinator, before the widened build
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

struct inner {
  int arr[2];
};

struct S {
  int x;
  int arr[2];
  struct inner in;
};

void members_of_a_local(int c)
{
  [[maybe_unused]] struct S s = {0, {1, 2}, {{3, 4}}};
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nonneg, s.arr, 2))
  CERASTES_INVARIANT(c > 0 ? true : cerastes_forall(nonneg, s.in.arr, 2))
  CERASTES_DECREASES(1 - k)
  while (k < 1) {
    k = k + 1;
  }
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, s.arr, 2));
  CERASTES_CHECK(c > 0 ? true : cerastes_forall(nonneg, s.in.arr, 2));
  (void)c;
}

void pointer_set_before(const struct S *lp, int c)
    CERASTES_REQUIRES(cerastes_reads(*lp) && cerastes_forall(nonneg, lp->arr, 2))
    CERASTES_ENSURES(cerastes_reads(*lp))
{
  [[maybe_unused]] const int *q = lp->arr;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nonneg, q, 2))
  CERASTES_DECREASES(1 - k)
  while (k < 1) {
    k = k + 1;
  }
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, q, 2));
  (void)lp;
  (void)q;
  (void)c;
}

void caller(void)
{
  struct S s = {0, {1, 2}, {{3, 4}}};
  members_of_a_local(0);
  pointer_set_before(&s, 0);
}
