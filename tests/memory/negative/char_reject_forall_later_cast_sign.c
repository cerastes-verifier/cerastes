// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/char_forall_copy_loop.c
// Pins: 0075 item 1's exception F1, a sign-changing conversion in a loop invariant: the later class's read b[k] of a plain char range under the cast (unsigned char), C's conversion of a signed type to the unsigned type of the same width (C23 6.3.1.3 p2: the value modulo 256, -1 becomes 255), is not value-preserving; the refusal stays (record 0075 item 1: every conversion that is not value-preserving, and every operator over a later class's read, in a loop invariant or a check; question 261): unsupported_annotation at the forall, the text "a computation over the read of a class other than the first"
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: rejected cerastes-unsupported_annotation at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_u(int k, const unsigned char *a, const char *b, int m)
{
  return !(0 <= k && k < m) || a[k] == (unsigned char)b[k];
}

int run(void)
    CERASTES_ENSURES(r, r == 0)
{
  unsigned char a[4] = {1, 2, 3, 4};
  char b[4] = {1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(same_u, a, b, i))  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)a[0];
  (void)b[0];
  return 0;
}
