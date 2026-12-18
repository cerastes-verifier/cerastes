// expect: error out-of-bounds @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_contract.c
// Pins: requires 0 <= i && T[i] > 0: the contract's read has a lower bound and no upper bound: the well-formedness row's upper conjunct (offset < 4) alone fails; kills the mutant that drops that conjunct (const_array_contract_unbounded.c fails by both bounds and cannot)
// Pre-registered from record 0075 item 11 (b) (the mutation lane of C2: the contract read's out-of-bounds row) (Part C2), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(0 <= i && T[i] > 0)  // <- here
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
