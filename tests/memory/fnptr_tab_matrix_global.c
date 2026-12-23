// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: D1 R3: a global matrix known in `main`
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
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

static unop m[2][2] = {{inc, dec}, {dec, inc}};

int main(void)
{
  CERASTES_CHECK(m[1][0] == dec && m[1][1] == inc);
  return m[1][0](1) == 7;
}
