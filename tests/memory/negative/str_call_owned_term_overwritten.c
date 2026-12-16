// expect: error precondition @ L28
// mode: c23, c++20
// twin: tests/memory/str_owned_calls_strlen.c
// Pins: 0075 item 6 (ii), row NEW-T (Audit B should-fix 2): the caller owns the string, overwrites its terminator (s[n] = 'x', n the length) and passes it on again: the callee's ghost is the entry length, the element at its end is no longer 0, so the terminator row fails at the call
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

void probe(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  s[n] = 'x';
  size_t m = my_strlen(s);  // <- here
  (void)m;
  s[n] = 0;
}
