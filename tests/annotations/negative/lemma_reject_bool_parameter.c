// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `bool` parameter of a lemma (integers only: `bool` is refused as for a ghost local)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a `bool` parameter of a lemma (integers only: `bool` is refused as for a ghost local)). UNSURE: `bool` is a keyword in C23 and C++; the reader's `lemma_param_rules` refuses it (the edg-backend's R10). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void bp(bool x) { })  // <- here

int keep(int x)
{
  return x;
}
