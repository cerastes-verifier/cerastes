// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function that holds a string literal and reads it in the loop, with a parameter it assigns: the `ensures` gives back that parameter's place at the `return` inside the loop, where the literal's share is still held
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: verifies in both modes
#include <cerastes.h>

int probe(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns(*p) && 0 <= r && r <= 10)
{
  const char *s = "abc";
  int *t = p;
  p = t;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (s[0] == 'a' && i == 3) {
      return i;
    }
    i++;
  }
  return 0;
}
