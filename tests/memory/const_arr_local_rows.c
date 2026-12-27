// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a frozen local `const` matrix with a run-time initializer: `m[i][j]`, a row lent, the matrix lent to a row parameter
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[1])
{
  return p[1];
}

static int cell(const int m[][2], int i, int j)
    CERASTES_REQUIRES(cerastes_reads_range(m, 2) && 0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, cerastes_reads_range(m, 2) && r == m[i][j])
{
  return m[i][j];
}

int use(int n, int i, int j)
    CERASTES_REQUIRES(0 <= n && n < 100 && 0 <= i && i < 2 && 0 <= j && j < 2)
{
  const int m[2][2] = {{n, 2}, {3}};
  int a = second(m[0]);
  int b = cell(m, i, j);
  CERASTES_CHECK(a == 2 && b == m[i][j] && m[0][0] == n && m[1][0] == 3 && m[1][1] == 0);
  return m[1][1] + (a - 2) + (b - b);
}

int main(void)
{
  return use(5, 1, 0);
}
