// expect: rejected cerastes-string @ L18
// mode: c23, c++20
// twin: tests/memory/str_term_range_count.c
// Pins: 0075 item 4 (T6, tag string, home M8): cerastes_strlen as a quantifier's argument other than alone or with a constant or a parameter added or subtracted (2 * strlen)
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>


CERASTES_PURE bool nonzero_below(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 0;
}

void f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
{
  CERASTES_CHECK(cerastes_forall(nonzero_below, s, 2 * cerastes_strlen(s)));  // <- here
}
