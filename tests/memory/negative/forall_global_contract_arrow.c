// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/forall_global_contract_struct.c
// Pins: 0082 items 6 and 7 (F3), M8: `p->x`, the element read through a member with no index, under a quantifier over a global array of structures in a contract (write `p[0].x`; `p[r].x` is accepted: `fill_rising` of the twin); reported at the quantifier's site
// The orchestrator's ruling: the read stays refused. First written for check.cpp's refusal (unsupported_expression at the read, L15); corrected once: the encoder now refuses it first, with the text of `*a` and at the site
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
};

CERASTES_PURE bool ge_head(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x >= p->x;
}

struct P v[3];

void arrow(void)
    CERASTES_REQUIRES(cerastes_reads(v) && cerastes_forall(ge_head, v, 3))
{
}
