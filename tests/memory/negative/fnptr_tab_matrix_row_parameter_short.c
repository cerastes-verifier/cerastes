// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_matrix_row_parameter.c
// Pins: D1: a one-row matrix is passed where two rows are asked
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

static int run(unop t[][2], int s, int e, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && 0 <= s && s < 2 && 0 <= e && e < 2)
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  if (t[s][e] != NULL)
  {
    return t[s][e](x);
  }
  return x;
}

int main(void)
{
  unop m[1][2] = {{inc, dec}};
  return run(m, 0, 0, 5) == 4;  // <- here
}
