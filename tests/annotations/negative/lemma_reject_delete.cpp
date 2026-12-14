// expect: rejected cerastes-ghost @ L12
// expect: rejected cerastes-ghost @ L12
// expect: rejected cerastes-ghost @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma written `= delete` (EDG accepts it in spec-only code, Audit F)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma written `= delete` (EDG accepts it in spec-only code, Audit F)).  A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void gone(int x) = delete)  // <- here

int keep(int x)
{
  return x;
}
