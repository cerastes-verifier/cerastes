// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/forall_global_contract_struct.c
// Pins: 0082 item 5 (F3), the framing row of f__wf in the post state over a global array of structures: `past_decl`, which has no body, ensures a quantifier over four elements of the three of v. That row is the only check of the clause: with it dropped the whole program verifies, and the lint does not see its loss (a row's being there at all is not asked, record 0082 item 11)
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

struct P v[3];

// only the contract speaks here: no body to check the ensures against, and `caller` reads nothing behind it
void past_decl(void)
    CERASTES_REQUIRES(cerastes_reads(v))
    // the fourth element does not exist
    CERASTES_ENSURES(cerastes_reads(v) && cerastes_forall(x_pos, v, 4)); // <- post

void caller(void)
    CERASTES_REQUIRES(cerastes_owns(v))
    CERASTES_ENSURES(cerastes_owns(v))
{
  past_decl();
}
