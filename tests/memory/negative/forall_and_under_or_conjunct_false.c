// expect: error check @ L19
// expect: error invariant-entry @ L28
// expect: error invariant-entry @ L40
// mode: c23, c++20
// twin: tests/memory/forall_and_under_or.c
// Pins: record 0086 item 8, question 2229: in `g || (forall .. && x)` in a `check`, a loop invariant and the invariant of a `do ... while (0)`, `x` alone is false (the quantifier holds): the rows of `x` are what fails
// Pre-registered from record 0086 (S19 Part B), written after its code and its mutation run (test-mutator-8), the lines read from the first run of the program on d1
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void in_check(int c)
{
  int b[4] = {1, 2, 3, -4};
  CERASTES_CHECK(c > 0 || (cerastes_forall(nonneg, b, 2) && b[3] >= 0));
  (void)b[0];
  (void)c;
}

void in_invariant(int c)
{
  int b[4] = {1, 2, 3, -4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (c > 0 || (cerastes_forall(nonneg, b, 2) && b[3] >= 0)))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)b[0];
  (void)c;
}

void in_do_while(int c)
{
  int b[4] = {1, 2, 3, -4};
  CERASTES_INVARIANT(c > 0 || (cerastes_forall(nonneg, b, 2) && b[3] >= 0))
  do {
  } while (0);
  (void)b[0];
  (void)c;
}
