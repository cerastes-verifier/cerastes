// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_array_range_arg.c
// Pins: M8: the same conflict for a read range: the callee holds K (it calls first()) and gets &K[0] as its range (it returns first(0) alone: a sum with the unconstrained result of first would overflow, a second error)
// Pre-registered from record 0075 item 11 (c) (part-c2-vir.md 2.10) (Part C2), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = {1, 2, 3, 4};

int first(size_t k)
    CERASTES_REQUIRES(k < 4)
{
  return K[k];
}

int holder_sum(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  return first(0);
}

int main(void)
{
  int v = holder_sum(K, 4);  // <- here
  (void)v;
  return 0;
}
