// expect: rejected cerastes-ghost @ L11
// expect: frontend-warning bad_return_type_on_main @ L11
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a ghost `main` (a lemma named `main`)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a ghost `main` (a lemma named `main`)). UNSURE: EDG may refuse `void main` itself in C++ (its own error, then the pin is a `frontend-error`-like rejection at the same line with another tag). A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void main(void) { })  // <- here

int keep(int x)
{
  return x;
}
