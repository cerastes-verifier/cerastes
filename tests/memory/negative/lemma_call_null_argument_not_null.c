// expect: error precondition @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_call_null_argument.c
// Pins: 0074 item 16 (d) and item 18 (the argument's value reaches the precondition row): `null_only(NULL)` against `requires p != NULL` fails at the ghost statement (one error; the lemma's own `ensures p != NULL` is its `requires`, so the lemma verifies)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one error, category `precondition` at the marked line (the lemma now requires `p != NULL` and the call passes `NULL`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void null_only(int *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(p != NULL)
{
})

void use_null(void)
{
  CERASTES_GHOST(null_only(NULL));  // <- here
}
