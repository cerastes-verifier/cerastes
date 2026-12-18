// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/const_array_range_arg.c
// Pins: the sub-range ends(&K[1], 3) is 2 + 4 = 6: claimed 7 fails at the return
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int tail(void)
    CERASTES_ENSURES(r, r == 7)
{
  return ends(&K[1], 3);  // <- here
}

int main(void)
{
  int b = tail();
  (void)b;
  return 0;
}
