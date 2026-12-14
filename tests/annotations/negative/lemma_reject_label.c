// expect: rejected cerastes-ghost @ L14
// expect: frontend-warning declared_but_not_referenced @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a label in a lemma (a label is refused on its own, without a `goto`)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a label in a lemma (a label is refused on its own, without a `goto`)). UNSURE: EDG's discretionary warning for an unused label (ignored by the harness). A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  done:;  // <- here
})

int keep(int x)
{
  return x;
}
