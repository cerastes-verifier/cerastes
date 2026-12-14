// expect: rejected cerastes-ghost @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `pure` function used as a statement in a lemma (a lemma calls lemmas only; a pure function belongs in an expression)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a `pure` function used as a statement in a lemma (a lemma calls lemmas only; a pure function belongs in an expression)). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int twice(int v)
    CERASTES_REQUIRES(0 <= v && v < 1000)
    CERASTES_ENSURES(r, r == 2 * v)
{
  return 2 * v;
}

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  twice(x);  // <- here
})

int keep(int x)
{
  return x;
}
