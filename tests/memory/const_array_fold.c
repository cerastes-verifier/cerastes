// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a read at a literal constant index: the C front end folds K[c] of a const array to the initializer's cell (dik_constant: rule E: no memory read, no holder); a global, a static local, a local and a zero-rest cell; in C++ the same program reads the memory (a non-constexpr const array does not fold) and verifies as well
// Pre-registered from record 0075 item 11 (d), (f) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {10, 20, 30};
static const int Z[4] = {1};

int from_global(void)
    CERASTES_ENSURES(r, r == 20)
{
  return K[1];
}

int from_static(void)
    CERASTES_ENSURES(r, r == 6)
{
  static const int T[2] = {5, 6};
  return T[1];
}

int from_local(void)
    CERASTES_ENSURES(r, r == 3)
{
  const int a[3] = {1, 2, 3};
  return a[2];
}

int from_rest(void)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[3];
}

int main(void)
{
  int x = K[0] + K[2];
  int a = from_global();
  int b = from_static();
  int c = from_local();
  int d = from_rest();
  CERASTES_CHECK(x == 40);
  CERASTES_CHECK(a + b + c + d == 29);
  (void)a;
  (void)b;
  (void)c;
  (void)d;
  return (int)(x - x);
}
