// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the read row with two indices: a row range over a matrix of function pointers, lent twice in one expression: the elements stay known
// From Re-read R3's probes (M4.7 session 5, question 749)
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

static int rd(unop (*t)[2])
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0][0] != NULL;
}

int main(void)
{
  unop m[2][2] = {{inc, dec}, {dec, inc}};
  int r = (rd(m) == 1) == (rd(m) == 2);
  CERASTES_CHECK(m[0][0] == inc);
  CERASTES_CHECK(m[1][0] == dec);
  return r;
}
