// expect: rejected cerastes-ghost @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma call in an `ensures`
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma call in an `ensures`). UNSURE: as the `requires` pin. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

int use(int x)
    CERASTES_REQUIRES(0 <= x)
    CERASTES_ENSURES(r, (lem(x), true))  // <- here
{
  return x;
}
