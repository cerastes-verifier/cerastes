// expect: rejected cerastes-ghost @ L15
// expect: frontend-warning declared_but_not_referenced @ L15
// expect: frontend-warning declared_but_not_referenced @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma's local declaration with two declarators (item 16 (f): one declarator each)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma's local declaration with two declarators (item 16 (f): one declarator each)). UNSURE: the line (the declaration statement's) and the tag (`cerastes-ghost`: the edg-backend's B3b). A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  int a = 1, b = 2;  // <- here
})

int keep(int x)
{
  return x;
}
