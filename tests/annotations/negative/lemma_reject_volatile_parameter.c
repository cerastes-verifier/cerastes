// expect: rejected cerastes-unsupported_type @ L10
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `volatile` parameter of a lemma (the existing signature reader refuses the type first: `unsupported_type`)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-unsupported_type` at the marked line (a `volatile` parameter of a lemma (the existing signature reader refuses the type first: `unsupported_type`)). UNSURE: a top-level qualifier on a by-value parameter: the reader must refuse the qualified type (the unqualified int is a lemma's) A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void vp(volatile int x) { })  // <- here

int keep(int x)
{
  return x;
}
