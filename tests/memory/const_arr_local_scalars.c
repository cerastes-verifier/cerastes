// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: frozen local `const` arrays of `bool`, of an enumeration and through a typedef, with constant and run-time initializers
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };
typedef const int C2[2];

static int get(const bool *p, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3) && 0 <= i && i < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == (p[i] ? 1 : 0))
{
  return p[i] ? 1 : 0;
}

int use(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n)
{
  const bool b[3] = {true, false};
  const bool q[3] = {n > 0, n > 1, false};
  const enum color c[2] = {BLUE};
  C2 a = {n, 2};
  int f = get(b, 0);
  int g = get(q, 2);
  CERASTES_CHECK(b[0] && !b[1] && !b[2] && c[0] == BLUE && c[1] == RED);
  CERASTES_CHECK(a[0] == n && a[1] == 2 && (q[0] == (n > 0)) && (q[1] == (n > 1)));
  return a[0] + f - 1 + g + (c[1] == RED ? 0 : 1);
}

int main(void)
{
  int r = use(5);
  CERASTES_CHECK(r == 5);
  return r - 5;
}
