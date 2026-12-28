// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/forall_global_contract.c
// Pins: 0082 item 11 (F3), the carrier of a framing row of a quantifier over a FORMAL that is framed by owns(g) through same(p, g) (the lint judges only its bounds): `wide` names five elements of the four that g has, a clause true of the dummy value 0, so that a disjunct over g's block without its bounds would lose this row
// Written by mutator-carriers as the carrier of a fault planted in the emitted Viper (record 0082 item 11); the row was written before the file's first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool same(const int *a, const int *b) CERASTES_REQUIRES(cerastes_reads_range(b, 1)) CERASTES_ENSURES(r, r == (a == b)) { return a == b; }

int g[4];

void wide(const int *p)
    CERASTES_REQUIRES(cerastes_owns(g) && same(p, g) && cerastes_forall(nonneg, p, 5)) // <- wide
    CERASTES_ENSURES(cerastes_owns(g))
{
  (void)p;
}
