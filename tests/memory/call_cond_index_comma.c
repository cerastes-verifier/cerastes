// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (b): a comma before the lending call, with a store or a sibling call on other objects: no false `unsequenced` (Audit C's B1)
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

static int h1(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int gr(int *p, int x)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0] == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == x && p[0] == 0)
{
  (void)p[0];
  return x;
}

int store(int c)
{
  int a[4] = {0};
  int b[4] = {0};
  int r = (h1(), gr(&a[c ? 1 : 0], 1)) + (b[2] = 1);
  CERASTES_CHECK(r == 2 && b[2] == 1);
  return r + b[2] - 1;
}

int calls(int c)
{
  int a[4] = {0};
  int b[4] = {0};
  int r = (h1(), gr(&a[c ? 1 : 0], 1)) + gr(&b[0], 1);
  CERASTES_CHECK(r == 2);
  return r;
}
