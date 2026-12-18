// expect: error out-of-bounds @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_contract.c
// Pins: requires T[i] > 0 with no bound on i: the contract's read of T[i] may be outside T: the well-formedness row of the contract fails (out-of-bounds, the contract's own text), reported at the requires clause
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(T[i] > 0)  // <- here
    CERASTES_ENSURES(r, r > 0)
{
  return T[i];
}

int main(void)
{
  int v = get(0);
  (void)v;
  return 0;
}
