// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: the `const` row parameters `const int m[][3]` and `const int (*m)[3]`, given a `const` matrix of static storage, a frozen local one, a mutable one behind a written cast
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

static const int C[2][3] = {{1, 2, 3}, {4, 5, 6}};
static int U[2][3] = {{7, 8, 9}, {1, 1, 1}};

int main(void)
{
  const int L[2][3] = {{9, 9, 9}, {8, 7, 6}};
  int a = sq(C, 2, 1) + ptr(C, 2);
  int c = sq(L, 2, 0) + ptr(L, 1);
  int b = sq((const int (*)[3])U, 2, 0) + ptr(C, 0);
  CERASTES_CHECK(a == 8 && c == 17 && b == 2);
  return (a - 8) + (c - 17) + (b - 2);
}
