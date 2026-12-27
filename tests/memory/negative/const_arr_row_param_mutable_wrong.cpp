// expect: error check @ L21
// mode: c++20
// twin: tests/memory/const_arr_row_param_mutable.cpp
// Pins: a `const` row parameter given a mutable matrix, the result claimed wrong
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int sq(const int m[][3], int n, int j)
    CERASTES_REQUIRES(cerastes_reads_range(m, n) && 0 < n && 0 <= j && j < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(m, n) && r == m[n - 1][j])
{
  return m[n - 1][j];
}

static int U[2][3] = {{7, 8, 9}, {1, 1, 1}};

int main(void)
{
  int a = sq(U, 2, 0);
  CERASTES_CHECK(a == 7);  // <- here
  return a;
}
