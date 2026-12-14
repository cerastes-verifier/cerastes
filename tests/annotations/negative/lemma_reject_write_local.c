// expect: rejected cerastes-ghost @ L15
// expect: frontend-warning set_but_not_used @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an assignment to a local of a lemma (a local is initialized and never assigned again)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked lines (an assignment to a local of a lemma (a local is initialized and never assigned again)).  A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  int y = 0;  // <- here2
  y = x;  // <- here
})

int keep(int x)
{
  return x;
}
