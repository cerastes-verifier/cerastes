// expect: rejected cerastes-ghost @ L15
// expect: frontend-warning declared_but_not_referenced @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: the address of a lemma's local (it would make the local a memory cell; the edg-backend's B4)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (the address of a lemma's local (it would make the local a memory cell; the edg-backend's B4)). UNSURE: the reader may also read `int *q = &y` as a pointer local with an address-of initializer and refuse at the same line with another message; one line either way. A2: the extra expect lines were read from the edg-backend-l3 / test-mutator-l2 probes of frozen/l1, not predicted.. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  int y = x;
  int *q = &y;  // <- here
})

int keep(int x)
{
  return x;
}
