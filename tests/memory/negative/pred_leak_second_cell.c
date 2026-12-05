// expect: error leak @ L24
// mode: c23, c++20
// twin: tests/memory/pred_leak_exemption.c
// Pins: 0069 item 7: the exemption is the disjunction over the ensures instances, not `true` whenever there is one
// Pre-registered from record 0069 item 7, before any run; one error: `leak` at the closing brace: only `c1`'s instance is handed back, so the exemption `x == c1` does not cover `c2`'s
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void keep_one(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1) && cell(c2))
    CERASTES_ENSURES(cell(c1))
{
  (void)c1;
  (void)c2;
}  // <- here
