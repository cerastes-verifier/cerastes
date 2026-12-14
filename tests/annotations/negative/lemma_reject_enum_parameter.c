// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (a lemma takes integers, not `bool` or an enumeration: `bool` has `lemma_reject_bool_parameter.c`): an enumeration parameter is refused
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-ghost` at the marked line. UNSURE: the text for a parameter (Audit L's s/s04.c printed the local's: `the local "c" of the type enum color`)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum color { RED, GREEN };

CERASTES_LEMMA(void lem(enum color c) { })  // <- here

int keep(int x)
{
  return x;
}
