// expect: rejected cerastes-unsupported_annotation @ L25
// expect: rejected cerastes-unsupported_annotation @ L32
// expect: rejected cerastes-unsupported_annotation @ L40
// expect: rejected cerastes-unsupported_annotation @ L48
// mode: c23, c++20
// twin: tests/memory/forall_left_of_or.c
// Pins: record 0086 "Not built": no negative position: under `!`, `!forall || g` (an implication from it), the condition of `?:`, and an existential written `!forall`
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-4), before its first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool negative(int i, const int *a, int n)
{
  return 0 <= i && i < n && a[i] < 0;
}

void under_not(void)
{
  int a[2] = {1, 2};
  CERASTES_CHECK(!cerastes_forall(nonneg, a, 2));
  (void)a[0];
}

void as_implication(int c)
{
  int a[2] = {1, 2};
  CERASTES_CHECK(!cerastes_forall(nonneg, a, 2) || c == 0);
  (void)a[0];
  (void)c;
}

void as_condition(int c)
{
  int a[2] = {1, 2};
  CERASTES_CHECK(cerastes_forall(nonneg, a, 2) ? c == 0 : c != 0);
  (void)a[0];
  (void)c;
}

void as_exists(void)
{
  int a[2] = {1, -2};
  CERASTES_CHECK(!cerastes_forall(negative, a, 2));
  (void)a[0];
}
