// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10: `&a[c]`, `a + c` over a named local array and `q + c` over a pointer variable that is not address-taken, as the pointer argument of a quantifier in a `check` (the quantified rows: the bound row, the marked row, the flag row, then the fact)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies. UNSURE: the pointer-variable base `q + 1` (probe a08: built by the encoder, refused by the checker's old text until C2 lifts it)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int use(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {-1, 2, 3, 4};
  int *q = a;
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 3));
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));
  CERASTES_CHECK(cerastes_forall(nonneg, q + 1, 3));
  (void)q;
  return a[0] + 1;
}
