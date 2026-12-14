// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `_Noreturn` lemma (C)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a `_Noreturn` lemma (C)). UNSURE: EDG may print its own warning for a `_Noreturn` function that returns, which the `rejected` expectation would then need as a `frontend-warning` line (C23 deprecates the keyword). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(_Noreturn void nr(int x) { })  // <- here

int keep(int x)
{
  return x;
}
