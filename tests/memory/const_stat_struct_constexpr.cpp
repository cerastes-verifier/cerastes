// expect: verified
// expect: native-ok
// mode: c++20
// Pins: C++ `constexpr` structures of static storage: folded member reads in a `static_assert` in a function and in an array bound, and the address taken
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

struct box {
  int k;
  int arr[2];
};

constexpr struct point P = {3, 4};
constexpr struct box B = {2, {10, 20}};

int holder(void)
    CERASTES_ENSURES(r, r == 7)
{
  static_assert(P.x == 3 && B.arr[1] == 20);
  const int *p = &P.y;
  return P.x + *p;
}

int main(void)
{
  const struct point *p = &P;
  int sizes[P.x] = {0, 0, 0};
  int v = holder();
  CERASTES_CHECK(v == 7 && p->x == 3 && B.k == 2 && B.arr[1] == 20);
  return sizes[2] + (v - 7) + (p->y - 4);
}
