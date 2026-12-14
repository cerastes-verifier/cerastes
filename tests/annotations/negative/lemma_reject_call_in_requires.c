// expect: rejected cerastes-ghost @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma call in a `requires` (item 16: not in a contract; the call is written as a comma expression so that EDG type-checks the attribute's argument)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma call in a `requires` (item 16: not in a contract; the call is written as a comma expression so that EDG type-checks the attribute's argument)). UNSURE: the tag (`cerastes-ghost`, or the annotation reader's own for a call of a spec-only routine) and the line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

void use([[maybe_unused]] int x)
    CERASTES_REQUIRES((lem(x), true))  // <- here
{
}
