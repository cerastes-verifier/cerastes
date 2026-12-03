// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 7 and 10 (probe a28): `p + 1` as the argument of a pure application whose callee does not read through it is the value form of item 7: the null and bound rows of `f__wf` (an address one past the end is allowed) and no read class
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies. UNSURE: today it reaches the checker's "the address `p + 1` of an array element in an annotation is not accepted yet" (the il-analyst's C2 lifts it)
#include <cerastes.h>

CERASTES_PURE int id(const int *, int n)
{
  return n;
}

int use(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && id(p + 1, n) == n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == n)
{
  (void)p;
  return n;
}
