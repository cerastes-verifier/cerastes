// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 and 18 (iv) (a lemma cannot drop or forge what it handles): an empty lemma that takes an instance (`requires cell(c)`) and hands it back (`ensures cell(c)`), and a caller that passes its instance through the call and still holds it at its own end (the leak rows hold in both)
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_instance_dropped.c, lemma_instance_not_held.c). UNSURE: an empty lemma body (as `ghost_e_lemma.c` writes `{ }`) with an instance in and out: the instance is neither a leak at the lemma's end nor missing at the caller's. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_GHOST(cell_keep(c));
}
