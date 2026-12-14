// expect: rejected cerastes-annotation_side_effect @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 18 (Audit L's should-fix 3, probes w/w01.c, w02.c): an increment in the argument of a lemma call in an ordinary function is `annotation_side_effect`, the tag a ghost initializer's `x++` has (`CERASTES_GHOST(int g = x++)`)
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-annotation_side_effect` at the marked line, once step 1 scans a lemma call's arguments (before the fix the encoder's reader printed `unsupported_expression`)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int n) { })

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  CERASTES_GHOST(lem(x++));  // <- here
  return x;
}
