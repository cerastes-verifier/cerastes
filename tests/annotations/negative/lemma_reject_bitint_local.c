// expect: rejected cerastes-ghost @ L15
// expect: frontend-warning declared_but_not_referenced @ L15
// expect: native-ok
// mode: c23
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a bit-precise integer (`_BitInt`) local of a lemma is refused (a lemma's locals are integers, object pointers and sequences). C23 only
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-ghost` at the marked line Corrected on the first run (question 160): the front end also prints the warning `declared_but_not_referenced` at the marked line (the local is declared and never read), so the expectation lists it as a `frontend-warning` line (the grammar of a rejected test's expected warnings).
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  _BitInt(8) b = 1;  // <- here
  CERASTES_CHECK(x < 1000);
})

int keep(int x)
{
  return x;
}
