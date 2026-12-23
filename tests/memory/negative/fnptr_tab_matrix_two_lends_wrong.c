// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_matrix_two_lends.c
// Pins: the wrong element of the second row claimed after the two lends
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
  CERASTES_CHECK(m[1][0] == inc);  // <- here
  return r;
}
