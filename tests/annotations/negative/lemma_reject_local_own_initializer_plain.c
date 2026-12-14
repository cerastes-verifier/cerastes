// expect: rejected cerastes-unsupported_declaration @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (Audit L's should-fix 2, probe m/m14.c): the bare self-initialization `int x = x;` of a lemma's local
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-unsupported_declaration` at the marked line
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  int x = x;  // <- here
  CERASTES_CHECK(n < 1000);
})

int keep(int x)
{
  return x;
}
