// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_copy.c
// Pins: a wrong value of the array member of a copied element of a `const` array of structures
#include <cerastes.h>
#include <stddef.h>

struct p {
  int x;
  int a[2];
};

static const struct p T[2] = {{1, {2, 3}}, {4, {5, 6}}};

int f(int i)
    CERASTES_REQUIRES(i == 1)
    CERASTES_ENSURES(r, r == 6)
{
  struct p t;
  t = T[i];
  CERASTES_CHECK(t.a[1] == 5);  // <- here
  t.a[1] = 9;
  CERASTES_CHECK(t.a[1] == 9 && T[1].a[1] == 6);
  return T[1].a[1] + (t.x - t.x);
}

int main(void)
{
  int r = f(1);
  CERASTES_CHECK(r == 6 && T[0].a[1] == 3);
  return r - r;
}
