// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/const_mem_dynamic.c
// Pins: `check(false)` at the end of `main`: nothing inconsistent stands in the caller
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
  return *q + a.count;
}

int main(void)
{
  int v = make(3);
  CERASTES_CHECK(v == 7);
  if (v != 7) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
