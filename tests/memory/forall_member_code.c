// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 6 (F2): an array member of scalars as the argument of a quantifier and a pure function in a check and in a loop invariant: a local structure's s.val, a pointer variable's q->val, a parameter's t->val, a global structure's gt.val and a `static` local structure's s.val (a named global in code); `of_check` and `of_invariant` are F-3's rows of forall_reject_member_array_code.c, now positives
// Pre-registered from record 0082 item 6 (F2), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool zero_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == 0;
}

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

struct table gt;

int of_check(void)
{
  struct table s = {4, {1, 2, 3, 4}};
  CERASTES_CHECK(cerastes_forall(pos_at, s.val, 4));
  CERASTES_CHECK(first(s.val, 4) == 1);
  return s.len;
}

int of_static_local(void)
{
  static struct table s = {4, {1, 2, 3, 4}};
  s.val[0] = 5;
  CERASTES_CHECK(cerastes_forall(pos_at, s.val, 1));
  return s.val[0];
}

int of_invariant(void)
{
  struct table s = {4, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pos_at, s.val, 4) && first(s.val, 4) == 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return s.len;
}

int fill_local(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct table s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(zero_at, s.val, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s.val[i] = 0;
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_forall(zero_at, s.val, 4));
  return s.val[3];
}

void fill_param(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(zero_at, t->val, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    t->val[i] = 0;
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_forall(zero_at, t->val, 4));
}

int through_variable(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct table s = {4, {1, 2, 3, 4}};
  struct table *q = &s;
  CERASTES_CHECK(cerastes_forall(pos_at, q->val, 4));
  CERASTES_CHECK(first(q->val, 4) == 1);
  return q->val[0];
}

int of_global(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(r, cerastes_owns(gt) && r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(zero_at, gt.val, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    gt.val[i] = 0;
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_forall(zero_at, gt.val, 4));
  return gt.val[0];
}
