// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an array parameter of a lemma (`int a[]`)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (an array parameter of a lemma (`int a[]`)). UNSURE: the parameter's type is the adjusted pointer `int *`, which a lemma may take; if the reader sees only the adjusted type this program verifies and the pin finds an unsound gap (Audit F lists arrays among the forms to refuse): then report it, do not edit the expectation. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void ap(int a[]) { })  // <- here

int keep(int x)
{
  return x;
}
