// expect: rejected cerastes-ghost @ L14
// expect: frontend-warning declared_but_not_referenced @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a local of a lemma without an initializer
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a local of a lemma without an initializer). UNSURE: EDG may print a warning for the unused local (then a `frontend-warning` line is needed); the reader may report a different line (the declaration's) than the statement's, here the same. A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  int y;  // <- here
})

int keep(int x)
{
  return x;
}
