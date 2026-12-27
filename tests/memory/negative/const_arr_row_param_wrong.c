// expect: error check @ L23
// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/const_arr_row_param.c
// Pins: a `const` row parameter given a `const` matrix and a frozen local one, the result claimed wrong
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int sq(const int m[][3], int n, int j)
    CERASTES_REQUIRES(cerastes_reads_range(m, n) && 0 < n && 0 <= j && j < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(m, n) && r == m[n - 1][j])
{
  return m[n - 1][j];
}

static const int C[2][3] = {{1, 2, 3}, {4, 5, 6}};

static int local(void)
{
  const int L[2][3] = {{9, 9, 9}, {8, 7, 6}};
  int c = sq(L, 2, 0);
  CERASTES_CHECK(c == 9);  // <- here
  return c;
}

int main(void)
{
  int a = sq(C, 2, 1);
  CERASTES_CHECK(a == 2);  // <- here
  return local();
}
