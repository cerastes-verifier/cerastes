// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: an element of a `static const` array of structures with an array member assigned to a local (`t = T[i]`): the copy holds the element's values, and a store into the copy leaves the table as it was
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
  CERASTES_CHECK(t.a[1] == 9 && T[1].a[1] == 6);
  return T[1].a[1] + (t.x - t.x);
}

int main(void)
{
  int r = f(1);
  CERASTES_CHECK(r == 6 && T[0].a[1] == 3);
  return r - r;
}
