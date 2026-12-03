// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: s.a + i on an array member and (a + i) + j composed, and a + i on a named array: the bound row only, with one past the end allowed (a + 3, a + i with i == 3), the commuted i + a, a read through a + 2
// Pre-registered from record 0065 item 2, before any run: verifies
#include <cerastes.h>

struct B {
  int a[3];
  int k;
};

int third(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  return *q;
}

int past(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = a + 3;
  return a[0];
}

int symbolic(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = a + i;
  return a[0];
}

int commuted(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = i + a;
  return a[0];
}

int member_elem(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct B s = {{1, 2, 3}, 4};
  return *(s.a + 1);
}

int member_symbolic(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_ENSURES(r, r == 1)
{
  struct B s = {{1, 2, 3}, 4};
  [[maybe_unused]] int *e = s.a + i;
  return s.a[0];
}

int composed(int i, int j)
    CERASTES_REQUIRES(0 <= i && i <= 2 && 0 <= j && j <= 3 - i)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = (a + i) + j;
  return a[0];
}
