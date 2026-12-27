// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `const` array of structures with a nested structure: the inner members, the zero-filled rest, `&T[i].in.b` lent
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct inner {
  int a;
  int b;
};

struct rec {
  struct inner in;
  int n;
};

static const struct rec R[3] = {{{1, 2}, 3}, {{4, 0}, 5}};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int inner_b(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == R[i].in.b)
{
  return R[i].in.b;
}

int main(void)
{
  int a = get(&R[0].in.b);
  int b = inner_b(1);
  CERASTES_CHECK(a == 2 && b == 0 && R[1].in.a == 4 && R[1].n == 5);
  CERASTES_CHECK(R[2].in.a == 0 && R[2].in.b == 0 && R[2].n == 0 && R[0].n == 3);
  return (a - 2) + b;
}
