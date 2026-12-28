// expect: error function-type:precondition @ L31
// mode: c23, c++20
// twin: tests/memory/forall_global_contract_forms.c
// Pins: 0082 item 11 (F3), the carrier of a function-pointer conversion row that reads without the array's own test (the lint does not ask it): `needy` requires a quantified clause that the type does not require, true of the dummy value 0, so that a row that read the dummy for a held element would lose this row; no check of Silicon's own stands behind a conversion
// Written by mutator-carriers as the carrier of a fault planted in the emitted Viper (record 0082 item 11); the row was written before the file's first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int g[4];

void needy(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(cerastes_reads(g))
{
}

typedef void reads_fn(void)
    CERASTES_REQUIRES(cerastes_reads(g))
    CERASTES_ENSURES(cerastes_reads(g));

void through_reads(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[0] = -1;
  reads_fn *f = needy; // <- needs
  f();
}
