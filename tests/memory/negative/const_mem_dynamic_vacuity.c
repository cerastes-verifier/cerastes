// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_dynamic.c
// Pins: `check(false)` in the callee that declares the structure
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static int make(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 2 * n + 1)
{
  struct item a = {n, n + 1};
  const int *q = &a.id;
  CERASTES_CHECK(*q == n);
  CERASTES_CHECK(false);  // <- here
  return *q + a.count;
}

int main(void)
{
  int v = make(3);
  CERASTES_CHECK(v == 7);
  if (v != 7) {
    return 1;
  }
  return 0;  // end
}
