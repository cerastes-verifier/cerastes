// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: the six update forms on an element of a local array of pointers (ps[1]++ and the rest), read back through the element
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>
#include <stddef.h>

int inc_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a;
  ps[1]++;
  return *ps[1];
}

int inc_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a;
  ++ps[1];
  return *ps[1];
}

int dec_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a + 2;
  ps[1]--;
  return *ps[1];
}

int dec_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a + 2;
  --ps[1];
  return *ps[1];
}

int add(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a;
  ps[1] += 2;
  return *ps[1];
}

int sub(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a + 2;
  ps[1] -= 2;
  return *ps[1];
}
