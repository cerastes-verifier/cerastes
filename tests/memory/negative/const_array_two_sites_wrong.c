// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/const_array_two_sites.c
// Pins: three sites of one K: the sum claimed to be 7 (it is 1 + 1 + 4 = 6): the postcondition fails at the return
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = {1, 2, 3, 4};

int triple(const char *p, const char *q, const char *s, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && r == p[0] + q[0] + s[n - 1])
{
  return p[0] + q[0] + s[n - 1];
}

int three(void)
    CERASTES_ENSURES(r, r == 7)
{
  return triple(K, K, K, 4);  // <- here
}

int main(void)
{
  int b = three();
  (void)b;
  return 0;
}
