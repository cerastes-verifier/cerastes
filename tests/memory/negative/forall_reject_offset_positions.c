// expect: rejected cerastes-unsupported_annotation @ L27
// expect: rejected cerastes-unsupported_annotation @ L41
// expect: rejected cerastes-unsupported_annotation @ L55
// expect: rejected cerastes-unsupported_annotation @ L67
// expect: rejected cerastes-unsupported_annotation @ L75
// expect: rejected cerastes-unsupported_annotation @ L83
// expect: rejected cerastes-unsupported_annotation @ L91
// expect: rejected cerastes-unsupported_annotation @ L98
// expect: rejected cerastes-unsupported_annotation @ L107
// mode: c23, c++20
// twin: tests/memory/forall_offset_strlen_older.c
// Pins: record 0086 item 8, question 2243 (c): in every position that item 8 opened (a loop invariant and a `check` under `||`, in a `?:` arm and left of `||`, the invariant of a `do ... while (0)`, a `requires` and an `ensures` left of `||`), a quantifier over `p + 1` or `&p[1]` is refused at its line.  Every program is right: `p` is alive
// Pre-registered from record 0086 items 6 to 8 and question 2243 (c) (test-mutator-1), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void invariant_right_of_or(int c)
{
  int a[3] = {1, 2, 3};
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nonneg, a + 1, 2))  // <- here
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  (void)a[0];
  (void)c;
}

void invariant_arm(int c)
{
  int a[3] = {1, 2, 3};
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(c > 0 ? cerastes_forall(nonneg, &a[1], 2) : 1)  // <- here
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  (void)a[0];
  (void)c;
}

void invariant_left_of_or(int c)
{
  int a[3] = {1, 2, 3};
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(cerastes_forall(nonneg, a + 1, 2) || c > 0)  // <- here
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  (void)a[0];
  (void)c;
}

void check_right_of_or(int c)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, a + 1, 2));  // <- here
  (void)a[0];
  (void)c;
}

void check_arm(int c)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(c > 0 ? cerastes_forall(nonneg, a + 1, 2) : 1);  // <- here
  (void)a[0];
  (void)c;
}

void check_left_of_or(int c)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 2) || c > 0);  // <- here
  (void)a[0];
  (void)c;
}

void once_invariant(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_INVARIANT(cerastes_forall(nonneg, a + 1, 2))  // <- here
  do {
  } while (0);
  (void)a[0];
}

void in_requires(const int *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && (cerastes_forall(nonneg, p + 1, 2) || c > 0))  // <- here
    CERASTES_ENSURES(cerastes_reads_range(p, 3))
{
  (void)p;
  (void)c;
}

void in_ensures(const int *p, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && cerastes_forall(nonneg, p + 1, 2))
    CERASTES_ENSURES(cerastes_reads_range(p, 3) && (cerastes_forall(nonneg, p + 1, 2) || c > 0))  // <- here
{
  (void)p;
  (void)c;
}
