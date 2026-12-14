// expect: rejected cerastes-unsupported_type @ L11
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a bit-precise integer (`_BitInt`) parameter of a lemma is refused (a lemma takes `int`-like integer types; every other type is M8). C23 only: `_BitInt` is not C++
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection at the marked line, `cerastes-unsupported_type` (the type check of the parameter). Corrected twice (question 160): the first draft listed `cerastes-ghost` alone; the probe on frozen/l2 printed both `ghost` and `unsupported_type`; the run on frozen/l2b (which removes the stray second error of a lemma signature pin) prints `unsupported_type` only
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(_BitInt(8) b) { })  // <- here

int keep(int x)
{
  return x;
}
