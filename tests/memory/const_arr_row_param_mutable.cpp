// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 7: the `const` row parameters given a mutable matrix of static storage and a mutable local one (C++: the front end adds the `const`)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int sq(const int m[][3], int n, int j)
    CERASTES_REQUIRES(cerastes_reads_range(m, n) && 0 < n && 0 <= j && j < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(m, n) && r == m[n - 1][j])
{
  return m[n - 1][j];
}

static int ptr(const int (*m)[3], int j)
    CERASTES_REQUIRES(cerastes_reads_range(m, 2) && 0 <= j && j < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(m, 2) && r == m[0][j])
{
  return m[0][j];
}

static int U[2][3] = {{7, 8, 9}, {1, 1, 1}};

int main(void)
{
  int mu[2][3] = {{2, 2, 2}, {3, 3, 3}};
  int a = sq(U, 2, 0) + ptr(U, 2);
  int c = sq(mu, 2, 1) + ptr(mu, 0);
  CERASTES_CHECK(a == 10 && c == 5);
  return (a - 10) + (c - 5);
}
