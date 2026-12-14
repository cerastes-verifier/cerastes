// expect: rejected cerastes-ghost @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (a): a lemma named in a ghost assignment's right-hand side (the call is no statement of its own)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma named in a ghost assignment's right-hand side (the call is no statement of its own)). UNSURE: the tag `cerastes-ghost` and the line (the lemma's name token, net 2 of the edg-backend's design; one error at the use, no other S1 report there). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

int use(int x)
    CERASTES_REQUIRES(0 <= x)
{
  CERASTES_GHOST(int g = 0);
  CERASTES_GHOST(g = (lem(x), 1));  // <- here
  return x;
}
