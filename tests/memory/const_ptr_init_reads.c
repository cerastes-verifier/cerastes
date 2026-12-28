// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (a): `*p` of a `const` array and of a `const` scalar, `(*p).m` and `pv->v[1]` of a `const` structure, each through a `const` pointer, in the code and in a contract
// Pre-registered from record 0078 item 11, before any run of this file: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int v[2];
};

static const int K[2] = {1, 2};
static const int N = 7;
static const struct S V = {3, {4, 5}};

static const int *const pk = K;
static const int *const pn = &N;
static const struct S *const pv = &V;

static int of_array(void)
    CERASTES_ENSURES(r, r == *pk && r == 1)
{
  int a = *pk;
  CERASTES_CHECK(a == 1);
  return a;
}

static int of_scalar(void)
    CERASTES_ENSURES(r, r == *pn && r == 7)
{
  int a = *pn;
  CERASTES_CHECK(a == 7);
  return a;
}

static int of_member(void)
    CERASTES_ENSURES(r, r == (*pv).a && r == 3)
{
  int a = (*pv).a;
  CERASTES_CHECK(a == 3);
  return a;
}

static int of_element(void)
    CERASTES_ENSURES(r, r == pv->v[1] && r == 5)
{
  int a = pv->v[1];
  CERASTES_CHECK(a == 5);
  return a;
}

int main(void)
{
  int a = of_array();
  int b = of_scalar();
  int c = of_member();
  int d = of_element();
  CERASTES_CHECK(a == 1 && b == 7 && c == 3 && d == 5);
  return a + b + c + d - 16;
}
