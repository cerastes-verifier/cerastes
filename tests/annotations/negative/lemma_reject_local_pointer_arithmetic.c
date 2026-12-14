// expect: rejected cerastes-ghost @ L13
// expect: frontend-warning declared_but_not_referenced @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a pointer local initialized by pointer arithmetic in a lemma (item 16 (c): refused, M8; the edg-backend's probe `pr/r20`)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a pointer local initialized by pointer arithmetic in a lemma (item 16 (c): refused, M8; the edg-backend's probe `pr/r20`)). UNSURE: the line (the initializer's, the statement's: one line) and the message (the edg-backend's B4). A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int *p)
{
  int *q = p + 1;  // <- here
})

int keep(int x)
{
  return x;
}
