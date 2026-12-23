// expect: verified
// expect: native-ok
// mode: c++20
// Pins: S4: a C++ `constexpr` table of function pointers: its elements are read as those of a `const` table
// From Audit R's probes (M4.7 session 5, S2 to S4)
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

static constexpr unop table[3] = {inc, nullptr, dec};

int main()
{
  unop p = table[2];
  CERASTES_CHECK(p == dec);
  int a = table[0](1);
  int b = p(1);
  return a > b;
}
