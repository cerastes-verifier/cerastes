// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L25
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 and the Not built list (home M8: M6's contract manifest): the direct form in the contract of a function with no body, and of a function with a marked pointer
// Pre-registered from record 0069 item 9 and edg-backend report 4, before any run; two refusals at the clause (UNSURE: the instance inside the direct form may draw its own refusal at the same line, in which case the first run lists it, question 160)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void ctx_bodiless(struct cell *c)
    CERASTES_ENSURES(cerastes_unfolding(cell(c), c->x) == 0);  // <- here

void ctx_marked(struct cell *c CERASTES_OWNING)
    CERASTES_REQUIRES(cell(c))  // <- here3
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x) == 0)  // <- here2
{
}
