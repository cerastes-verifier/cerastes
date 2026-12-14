// expect: rejected cerastes-ghost @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (a): a lemma named in the condition of an `if` in a lemma's body (a sub-expression of a body statement: the edg-backend's `pr/r19`)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma named in the condition of an `if` in a lemma's body (a sub-expression of a body statement: the edg-backend's `pr/r19`)). UNSURE: the tag `cerastes-ghost` and the line (the lemma's name token, net 2 of the edg-backend's design; one error at the use, no other S1 report there). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

CERASTES_LEMMA(void outer(int x)
    CERASTES_REQUIRES(0 <= x)
{
  if ((lem(x), x > 0)) {  // <- here
  }
})

int keep(int x)
{
  return x;
}
