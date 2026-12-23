// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: S2: an automatic array of structures with a table member takes an initializer, as with a table of enumerations
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct tab
{
  unop t[2];
};

int main(void)
{
  struct tab a[2] = {{{inc, NULL}}, {{NULL, inc}}};
  struct tab b = a[0];
  CERASTES_CHECK(a[1].t[1] == inc && a[0].t[1] == NULL);
  return b.t[0](1);
}
