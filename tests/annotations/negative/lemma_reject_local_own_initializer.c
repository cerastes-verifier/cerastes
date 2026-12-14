// expect: rejected cerastes-unsupported_declaration @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (Audit L's should-fix 2, probes m/m10.cpp, m12.c): a lemma's local used in its own initializer is refused as in an ordinary function (`a local variable used in its own initializer`), not an internal error
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-unsupported_declaration` at the marked line (an ordinary function prints it at the variable's reference: Audit L's m13.c). Before the fix the reader printed `internal_inconsistency` and exited 3
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
{
  int x = x + 1;  // <- here
  CERASTES_CHECK(n < 1000);
})

int keep(int x)
{
  return x;
}
