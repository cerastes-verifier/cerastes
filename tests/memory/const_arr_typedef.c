// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `const` array reached through a typedef that is itself `const` and through `__typeof__`, read and lent as a range, beside a plain typedef with `const` on the declarator (accepted before Part A)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

typedef const int T3[3];
typedef int A3[3];

static T3 K = {1, 2, 3};
static const A3 L = {4, 5, 6};
static const __typeof__(K) M = {7, 8};

static int sum3(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_REQUIRES(0 <= p[0] && p[0] < 100 && 0 <= p[1] && p[1] < 100 && 0 <= p[2] && p[2] < 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p[0] + p[1] + p[2])
{
  return p[0] + p[1] + p[2];
}

int main(void)
{
  int a = sum3(K);
  int b = sum3(L);
  int c = sum3(M);
  CERASTES_CHECK(a == 6 && b == 15 && c == 15);
  CERASTES_CHECK(K[2] == 3 && L[1] == 5 && M[2] == 0);
  return (a - 6) + (b - 15) + (c - 15);
}
