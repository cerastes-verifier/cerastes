// expect: error precondition @ L31
// mode: c23, c++20
// twin: tests/memory/forall_global_contract.c
// Pins: 0082 item 11 (F3), the carrier of a call's row that reads without the array's own test (the lint does not ask it): `negative_call` calls with g[0] == -1, and the callee's quantified clause is true of the dummy value 0, so that a call row that read the dummy for a held element would lose this row
// Written by mutator-carriers as the carrier of a fault planted in the emitted Viper (record 0082 item 11); the row was written before the file's first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int g[4];

int second(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r >= 0)
{
  return g[1];
}

int negative_call(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g[0] = -1;
  g[1] = 2;
  g[2] = 3;
  g[3] = 4;
  return second(); // <- pre
}
