// expect: rejected cerastes-ghost @ L15
// expect: frontend-warning set_but_not_used @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (the locals of a lemma): a local of a lemma with an alignment specifier (`alignas(16)`) is refused (`the local "y" with an attribute`; an attribute can change what the object means, so none is read: Audit L's probes a/a45.c, s/s02.c)
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-ghost` at the marked line (the local's declaration). UNSURE: `alignas` is a keyword in C23 and in C++, an alignment specifier the front end keeps as an attribute of the variable (Audit L's s02.c with `_Alignas(16)` printed the same text) Corrected on the first run (question 160): the front end also prints the warning `set_but_not_used` at the marked line (the local is declared and never read), so the expectation lists it as a `frontend-warning` line (the grammar of a rejected test's expected warnings).
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  alignas(16) int y = x;  // <- here
  CERASTES_CHECK(y == x);
})

int keep(int x)
{
  return x;
}
