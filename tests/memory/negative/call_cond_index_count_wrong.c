// expect: error precondition @ L35
// mode: c23, c++20
// twin: tests/memory/call_cond_index_count.c
// Pins: record 0086 item 10 (b): the count may be 3, which the callee's `requires` refuses
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

static int h1(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int h2(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int gn(int *p, int n, int x)
    CERASTES_REQUIRES(1 <= n && n <= 2)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == x)
{
  (void)n;
  (void)p;
  return x;
}

int pass(int c)
{
  int a[4] = {0};
  int b[4] = {0};
  int r = gn(&a[0], c ? 3 : 1, h1()) + gn(&b[0], 1, (h2(), 1));
  CERASTES_CHECK(r == 2);
  return r;
}
