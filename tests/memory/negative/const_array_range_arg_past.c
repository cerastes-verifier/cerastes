// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_array_range_arg.c
// Pins: a count of 5 for the four-element array: the shape row fails at the call (as global_array_range_call_past.c does for a mutable global: permission at the call)
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int whole(void)
{
  return ends(K, 5);  // <- here
}

int main(void)
{
  int a = whole();
  (void)a;
  return 0;
}
