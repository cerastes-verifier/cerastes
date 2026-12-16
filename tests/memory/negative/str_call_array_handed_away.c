// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 (iii), row NEW-P (Audit B should-fix 2; the self-test case str_call_array_handed_away): the array is handed to a callee that takes it (owns_range, no ensures), then passed as a string: the wildcard read of every element up to the end is not held
// Pre-registered from the orchestrator's message after Audit B (auditor-report-3 should-fix 1 and 2), before any run on frozen/b2 (the category is the auditor's probe on frozen/b1: see the report)
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

void eat(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n));

size_t away(void)
{
  char buf[4] = {1, 2, 0, 0};
  eat(buf, 4);
  return my_strlen(buf);  // <- here
}
