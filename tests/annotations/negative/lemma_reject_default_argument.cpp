// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma with a default argument
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma with a default argument). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void da(int x = 1) { })  // <- here

int keep(int x)
{
  return x;
}
