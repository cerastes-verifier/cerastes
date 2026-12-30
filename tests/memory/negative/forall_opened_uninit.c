// expect: error uninitialized @ L23
// expect: error uninitialized @ L38
// expect: error uninitialized @ L51
// mode: c23, c++20
// twin: tests/memory/forall_or_right_invariant.c
// Pins: record 0086 item 8: an element that is not initialized, under a quantifier on the right of `||` in a loop invariant and in the invariant of a `do ... while (0)`, and in the conjunct beside a quantifier (question 2229); every element read once, in a test that holds for every value, so only the initialization rows fail
// Pre-registered from record 0086 (S19 Part B), written after its code and its mutation run (test-mutator-8), the lines read from the first run of the program on d1
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool any(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] % 1 == 0;
}

void in_invariant(int c)
{
  int a[4];
  a[0] = 1;
  a[1] = 2;
  a[2] = 3;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (c > 0 || cerastes_forall(any, a, 4)))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)a[0];
  (void)c;
}

void in_do_while(int c)
{
  int a[4];
  a[0] = 1;
  a[1] = 2;
  a[2] = 3;
  CERASTES_INVARIANT(c > 0 || cerastes_forall(any, a, 4))
  do {
  } while (0);
  (void)a[0];
  (void)c;
}

void beside(int c)
{
  int b[4];
  b[0] = 1;
  b[1] = 2;
  b[2] = 3;
  CERASTES_CHECK(c > 0 || (cerastes_forall(any, b, 2) && b[3] % 1 == 0));
  (void)b[0];
  (void)c;
}
