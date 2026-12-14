// expect: rejected cerastes-ghost @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (a): the address of a lemma named in a `check` (item 16 (a): an address, not only a call)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (the address of a lemma named in a `check` (item 16 (a): an address, not only a call)). UNSURE: the tag `cerastes-ghost` and the line (the lemma's name token, net 2 of the edg-backend's design; one error at the use, no other S1 report there); EDG may print its own warning for comparing a function's address with 0 (a `frontend-warning` line would then be added, the line staying). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

void use([[maybe_unused]] int x)
    CERASTES_REQUIRES(0 <= x)
{
  CERASTES_CHECK(&lem != 0);  // <- here
}
