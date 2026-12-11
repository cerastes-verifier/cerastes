// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 (b) and 18 (Audit G note 5; auditor probe audit-g/f03_ifconstexpr_selected.cpp): ghost code in the SELECTED branch of an `if constexpr (true)` in a non-template function is refused too (narrower than item 13 (b), fail closed: the `check` after it would be false and must not be reported as a check failure)
// Pre-registered from Audit G (auditor-report-2.md, note 5; the build's text today: ghost code that does not stand as a statement directly in a braced block of the body of a function), before any run: one rejection `ghost` at the ghost local (the marked line), the `check` is not reached. A hand correction of the tag or a second line is possible (question 160)
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  if constexpr (true) {
    CERASTES_GHOST(int g = 1);  // <- here
    CERASTES_CHECK(g == 2);
  }
  return x;
}
