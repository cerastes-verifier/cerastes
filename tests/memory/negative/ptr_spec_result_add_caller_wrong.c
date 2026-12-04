// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_add.c
// Pins: 0065 item 7: the caller's check names a + 2 but the callee's ensures gives r == p + 1 with p := a: the check fails at the check (the substituted base is the caller's array)
// Pre-registered from record 0065 item 7 (Part C), before any run: check at the check
#include <cerastes.h>

int *at(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{
  (void)n;
  return p + i;
}

void use(void)
{
  int a[3] = {1, 2, 3};
  int *e = at(a, 3, 1);
  CERASTES_CHECK(e == a + 2);  // <- here
  (void)e;
}
