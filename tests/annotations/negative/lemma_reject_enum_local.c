// expect: rejected cerastes-ghost @ L17
// expect: frontend-warning declared_but_not_referenced @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an enumeration local of a lemma is refused (Audit L's probe s/s04.c: `the local "c" of the type enum color`)
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-ghost` at the marked line (Audit L's s/s04.c printed exactly this error) Corrected on the first run (question 160): the front end also prints the warning `declared_but_not_referenced` at the marked line (the local is declared and never read), so the expectation lists it as a `frontend-warning` line (the grammar of a rejected test's expected warnings).
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum color { RED, GREEN };

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  enum color c = RED;  // <- here
  CERASTES_CHECK(x < 1000);
})

int keep(int x)
{
  return x;
}
