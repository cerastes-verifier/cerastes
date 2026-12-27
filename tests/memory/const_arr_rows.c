// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `static const` matrix: `M[i][j]` at symbolic indices, `M[i]` lent as a row, `M` lent to a `const` row parameter
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const int M[3][2] = {{1, 2}, {3}, {5, 6}};

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[1])
{
  return p[1];
}

static int cell(const int m[][2], int n, int i, int j)
    CERASTES_REQUIRES(cerastes_reads_range(m, n) && 0 <= i && i < n && 0 <= j && j < 2)
    CERASTES_ENSURES(r, cerastes_reads_range(m, n) && r == m[i][j])
{
  (void)n;
  return m[i][j];
}

int at(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 3 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == M[i][j])
{
  return M[i][j];
}

int main(void)
{
  int f = M[2][1];
  int a = second(M[2]);
  int b = cell(M, 3, 1, 0);
  int c = at(0, 1);
  CERASTES_CHECK(a == 6 && b == 3 && c == 2);
  CERASTES_CHECK(M[1][1] == 0 && M[2][0] == 5 && f == 6);
  return (a - 6) + (b - 3) + (c - 2) + (f - 6);
}
