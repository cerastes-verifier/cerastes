// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 and item 11 (a direct-form error is reported at the contract's C line): `P(a)` of a direct form must be an instance of the same contract; `cell(d)` is not (the clause spans two lines, so the line is that of the macro use, `CERASTES_ENSURES(`)
// Pre-registered from record 0069 item 9, before any run (UNSURE of the tag; the line is the macro-use line P87 (b) found for the comma and its call); rejected: `unsupported_annotation` at the clause
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void f(struct cell *c, struct cell *d)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) &&  // <- here
                     cerastes_unfolding(cell(d), d->x) == 0)
{
  (void)d;
}
