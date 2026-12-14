// expect: error leak @ L24
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_instance_returned.c
// Pins: 0074 item 18 (iv), the lemma's allocation leak row (`forperm t [t.tok]`) at its closing brace: a lemma that takes `cell(c)`, unfolds it and neither folds it back nor frees the block leaves the allocation's token held (one error; `lemma_instance_dropped.c` leaves the instance FOLDED, so only the instance row fires there)
// Pre-registered from record 0074 (Part L), before any run (mutation lane, test-mutator-mut): one error, category `leak` at the lemma's closing brace (the lemma unfolds `cell(c)` and the body ends: the token and the field of the block are still held, the instance is not). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_LEMMA(void cell_unfold_only(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_REQUIRES(1 == 1)
{
  CERASTES_UNFOLD(cell(c));
})  // <- here

void use_cell([[maybe_unused]] struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_REQUIRES(1 == 1)
{
  CERASTES_GHOST(cell_unfold_only(c));
}
