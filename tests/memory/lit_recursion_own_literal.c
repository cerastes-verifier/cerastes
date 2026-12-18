// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: depth names "abc" and calls my_strlen("abc") at its base inside a recursion. EXPECTATION CORRECTED under question 160 (first run on frozen/c1, test-mutator-c3's report 1; the orchestrator's decision): pre-registered as a false alarm (`permission` at the call: a holder carries only the fixed share write / (L + 1) of the literal's cells, and the call of my_strlen needs a share for the callee's atom), now `verified` in both modes: depth re-lends its own group to its recursive call (the lend of part-c-vir.md 1.3 suffices), and my_strlen is not a holder (it names no literal), so nothing is kept back. go-c1.md section 2's intended false alarm is pinned by lit_recursion_own_literal_keeps_alarm.c
// Pre-registered from record 0075 item 9 (go-c1.md section 2: a recursive holder that passes its own literal as a string argument) (Part C1), before any run: permission at the call (a false alarm by design); CORRECTED under question 160 to verified in both modes, the reason in the Pins line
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

size_t depth(size_t n)
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return my_strlen("abc");
  }
  return depth(n - 1);
}
