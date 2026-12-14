// expect: error leak @ L23
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_instance_returned.c
// Pins: 0074 item 18 (iv) (`pred_leak_dispose_missing.c`'s rule for a lemma): a lemma that takes an instance and neither gives it back nor consumes it leaks at its closing brace (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `leak` at the marked line (the lemma takes the instance and does not give it back (no `ensures cell(c)`); the caller's `ensures` is dropped as well, so the lemma is the only failing thing). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_REQUIRES(1 == 1)
{
})  // <- here

void use_cell([[maybe_unused]] struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_REQUIRES(1 == 1)
{
  CERASTES_GHOST(cell_keep(c));
}
