// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_literal.c
// Pins: in the function that holds a literal, the value 3 returned from inside the loop is past the `ensures` bound 2
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>

int probe(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns(*p) && 0 <= r && r <= 2)
{
  const char *s = "abc";
  int *t = p;
  p = t;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (s[0] == 'a' && i == 3) {
      return i;  // <- here
    }
    i++;
  }
  return 0;
}
