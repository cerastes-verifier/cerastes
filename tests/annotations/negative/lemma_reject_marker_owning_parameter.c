// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (f): a lemma parameter with the `owning` marker (item 16 (f): a parameter with a marker; the edg-backend's R8: any attribute other than a contract clause on a lemma or a parameter)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma parameter with the `owning` marker (item 16 (f): a parameter with a marker; the edg-backend's R8: any attribute other than a contract clause on a lemma or a parameter)). UNSURE: whether EDG accepts the nested attribute on a parameter inside the ghost attribute's argument in both modes (the edg-backend's R8 says it reads it); an EDG error would replace the cerastes one and the line stays. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void mk(CERASTES_OWNING int *p) { })  // <- here

int keep(int x)
{
  return x;
}
