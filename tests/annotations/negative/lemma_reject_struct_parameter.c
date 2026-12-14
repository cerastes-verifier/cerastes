// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma parameter of a structure type passed by value
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma parameter of a structure type passed by value). UNSURE: the tag (`cerastes-ghost`, or a type tag of the annotation reader). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

struct pt {
  int a;
};

CERASTES_LEMMA(void sp(struct pt p) { })  // <- here

int keep(int x)
{
  return x;
}
