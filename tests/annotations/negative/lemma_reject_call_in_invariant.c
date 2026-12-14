// expect: rejected cerastes-ghost @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma call in a loop invariant
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma call in a loop invariant). UNSURE: as the `requires` pin. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

void spin(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (lem(i), true))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
