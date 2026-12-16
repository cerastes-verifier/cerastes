// expect: error termination @ L18
// mode: c23, c++20
// twin: tests/memory/str_strlen_recursive.c
// Pins: 0075 item 4 (a function measure over cerastes_strlen, Audit B should-fix 2): the recursive call passes s itself, so strlen(s) does not decrease
// Pre-registered from the orchestrator's message after Audit B (auditor-report-3 should-fix 1 and 2), before any run on frozen/b2 (the category is the auditor's probe on frozen/b1: see the report)
#include <cerastes.h>
#include <stddef.h>


size_t rec(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
    CERASTES_DECREASES(cerastes_strlen(s))
{
  if (s[0] == 0) {
    return 0;
  }
  return rec(s);  // <- here
}
