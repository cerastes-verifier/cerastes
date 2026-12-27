// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a matrix member of a `static const` structure: `S.g[i][j]`, a row lent, the zero fill
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct grid {
  int g[2][3];
  int n;
};

static const struct grid S = {{{1, 2, 3}, {4}}, 9};

static int mid(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p[1])
{
  return p[1];
}

int at(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3)
    CERASTES_ENSURES(r, r == S.g[i][j])
{
  return S.g[i][j];
}

int main(void)
{
  int a = 0;
  a = mid(S.g[0]);
  int b = at(1, 0);
  CERASTES_CHECK(a == 2 && b == 4 && S.g[1][1] == 0 && S.g[1][2] == 0 && S.g[0][2] == 3 && S.n == 9);
  return (a - 2) + (b - 4);
}
