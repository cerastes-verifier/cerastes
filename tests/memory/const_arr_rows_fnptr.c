// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `const` matrix of function pointers, called through `M[i][j]` and tested against null
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const M[2][2] = {{inc, dec}, {dec}};

int use(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 1)
{
  return M[i][0] != NULL;
}

int main(void)
{
  int a = use(1);
  CERASTES_CHECK(a == 1 && M[0][0] == inc && M[0][1] == dec && M[1][0] == dec && M[1][1] == NULL);
  int b = M[0][0](5);
  return (a - 1) + (b - b);
}
