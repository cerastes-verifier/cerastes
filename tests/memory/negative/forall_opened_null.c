// expect: error lifetime @ L20
// expect: error null-dereference @ L20
// expect: error lifetime @ L28
// expect: error null-dereference @ L28
// mode: c23, c++20
// twin: tests/memory/forall_or_right_check.c
// Pins: record 0086 item 8: a quantifier over a null pointer, on the right of `||` in a `check` and in the invariant of a `do ... while (0)`
// Pre-registered from record 0086 (S19 Part B), written after its code and its mutation run (test-mutator-8), the lines read from the first run of the program on d1
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void in_check(const int *p, int c)
    CERASTES_REQUIRES(p == NULL)
{
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, p, 2));
  (void)p;
  (void)c;
}

void in_do_while(const int *p, int c)
    CERASTES_REQUIRES(p == NULL)
{
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nonneg, p, 2))
  do {
  } while (0);
  (void)p;
  (void)c;
}
