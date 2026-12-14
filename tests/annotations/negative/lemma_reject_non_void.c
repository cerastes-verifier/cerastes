// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma that returns `int` (a lemma returns `void`)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma that returns `int` (a lemma returns `void`)). UNSURE: the `return x;` inside may be reported as its own error at the same line (one line, so one expectation line unless the reader reports twice). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(int nv(int x) { return x; })  // <- here

int keep(int x)
{
  return x;
}
