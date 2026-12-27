// expect: verified
// expect: native-ok
// Pins: record 0020, question 1607: the shapes of `negative/reject_vla_bound_forms.cpp` with constant bounds are read as before
#include <cerastes.h>

int shapes(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int x = (int)sizeof(((int (*)[3])0)[0][0]);
  CERASTES_CHECK(x == 4);
  [[maybe_unused]] int c = static_cast<__typeof__(((int (*)[2 + 1])0)[0][0])>(3);
  CERASTES_CHECK(c == 3);
  [[maybe_unused]] __typeof__(((int (*)[3])0)[0][0]) t = 3;
  CERASTES_CHECK(t == 3);
  [[maybe_unused]] bool b = n == 2 && sizeof(int[3]) != 0;
  CERASTES_CHECK(!b);
  [[maybe_unused]] int v = 0 ? (int)sizeof(int[3]) : 4;
  CERASTES_CHECK(v == 4);
  { { [[maybe_unused]] int w = (int)sizeof(((int (*)[2])0)[0][0]); CERASTES_CHECK(w == 4); } }
  [[maybe_unused]] decltype(+((int (*)[3])0)[0][0]) d = n;
  CERASTES_CHECK(d == 1);
  typedef __typeof__(((int (*)[3])0)[0][0]) U;
  U u = 1;
  [[maybe_unused]] static int s = (int)sizeof(((int (*)[3])0)[0][0]);
  return u;
}
