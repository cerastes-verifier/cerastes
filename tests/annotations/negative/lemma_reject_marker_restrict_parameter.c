// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (f): a lemma parameter with the `restrict` qualifier (item 16 (f): a parameter with a marker; C only: `restrict` is not C++)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma parameter with the `restrict` qualifier (item 16 (f): a parameter with a marker; C only: `restrict` is not C++)). UNSURE: the tag and message (the type `int *restrict` is a qualified pointer type: refused by the parameter rule or by the marker rule), one line either way. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void rs(int *restrict p) { })  // <- here

int keep(int x)
{
  return x;
}
