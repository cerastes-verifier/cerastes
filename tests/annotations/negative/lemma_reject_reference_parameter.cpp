// expect: rejected cerastes-unsupported_type @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a reference parameter of a lemma (the existing signature reader refuses the type first: `unsupported_type`)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-unsupported_type` at the marked line (a reference parameter of a lemma (the existing signature reader refuses the type first: `unsupported_type`)). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void rp(int& x) { })  // <- here

int keep(int x)
{
  return x;
}
