// expect: rejected cerastes-ghost @ L11
// expect: rejected cerastes-ghost @ L11
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: `[[noreturn]]` after the declarator-id of a lemma (the other way to write it; the leading form is EDG's)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (`[[noreturn]]` after the declarator-id of a lemma (the other way to write it; the leading form is EDG's)). UNSURE: (a) whether EDG accepts the attribute after the declarator-id in both modes (a front-end error would replace the cerastes one and the line stays); (b) the cerastes refusal covers any attribute on a lemma's declarator that is not a contract clause. A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void nr [[noreturn]] (int x) { })  // <- here

int keep(int x)
{
  return x;
}
