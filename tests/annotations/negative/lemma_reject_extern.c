// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an `extern` lemma (any declared storage class is refused; the edg-backend's R5)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (an `extern` lemma (any declared storage class is refused; the edg-backend's R5)). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(extern void ex(int x) { })  // <- here

int keep(int x)
{
  return x;
}
