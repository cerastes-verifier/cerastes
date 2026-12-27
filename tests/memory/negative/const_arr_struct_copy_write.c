// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_copy.c
// Pins: a store into the copy of a `const` array's element claimed to change the table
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
  CERASTES_CHECK(t.x == 4 && t.a[0] == 5 && t.a[1] == 6);
  t.a[1] = 9;
  CERASTES_CHECK(T[1].a[1] == 9);  // <- here
  return T[1].a[1] + (t.x - t.x);
}

int main(void)
{
  int r = f(1);
  CERASTES_CHECK(r == 6 && T[0].a[1] == 3);
  return r - r;
}
