// expect: rejected cerastes-unsupported_annotation @ L37
// expect: rejected cerastes-unsupported_annotation @ L54
// expect: rejected cerastes-unsupported_annotation @ L63
// mode: c23, c++20
// twin: tests/memory/forall_member_named_local.c
// Pins: record 0086 item 8, question 2243 (c): in a position that item 8 opened, a member array reached through a pointer (`lp->arr`, `lp->in.arr`, `(*sp).arr`) as the argument of a quantifier over no elements is refused at its line, with a pointer whose object has ended (a loop invariant under `||` and in a `?:` arm) or is freed (an `ensures` left of `||`)
// Pre-registered (test-mutator-1) from question 2243 (c) as widened by the coordinator, after edg-backend-Q's measurement and before the widened build
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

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

void ended_under_or(int c)
{
  [[maybe_unused]] struct S *lp = NULL;
  {
    struct S b = {0};
    lp = &b;
  }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_DECREASES(1 - k)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nonneg, lp->arr, 0))  // <- here
  while (k < 1) {
    k = k + 1;
  }
  (void)c;
}

void ended_in_arm(int c)
{
  [[maybe_unused]] struct S *lp = NULL;
  {
    struct S b = {0};
    lp = &b;
  }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_DECREASES(1 - k)
  CERASTES_INVARIANT(c > 0 ? true : cerastes_forall(nonneg, lp->in.arr, 0))  // <- here
  while (k < 1) {
    k = k + 1;
  }
  (void)c;
}

void freed_in_ensures(struct S *sp, int c)
    CERASTES_REQUIRES(cerastes_owns_block(sp))
    CERASTES_ENSURES(cerastes_forall(nonneg, (*sp).arr, 0) || c > 0)  // <- here
{
  free(sp);
  (void)c;
}
