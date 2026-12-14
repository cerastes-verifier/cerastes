// expect: error permission @ L29
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_instance_returned.c
// Pins: 0074 items 16 and 18 (the call's precondition rows at the ghost statement's line; 0070's rule that a call needs the instances): a lemma call whose `requires` holds an instance the caller does not hold fails at the ghost statement (one error; the lemma's `ensures cell(c)` is assumed afterwards, so the caller's own `ensures` holds)
// Pre-registered from record 0074 (Part L), before any run: one error, category `permission` at the marked line (the caller no longer requires `cell(c)`, so the lemma's `requires cell(c)` needs an instance it does not hold). UNSURE: the category (`permission`, as a call that needs a permission the caller lacks) and that nothing else is reported (a `lifetime` error for the unused pointer parameter was seen once, for a parameter without a contract: `[[maybe_unused]]` avoids the use). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_LEMMA(void cell_keep(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
})

void use_cell([[maybe_unused]] struct cell *c)
    CERASTES_REQUIRES(1 == 1)
    CERASTES_ENSURES(cell(c))
{
  CERASTES_GHOST(cell_keep(c));  // <- here
}
