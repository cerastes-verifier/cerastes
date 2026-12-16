// expect: rejected cerastes-string @ L20
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_chain.c
// Pins: 0075 item 6 (iv) (edg-backend-b3's chain fix on frozen/b2): a link of a chain of locals written after the copy (const char *r = q; q++; f(r)) is refused at the call, as the chain with a write before the copy is
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

size_t f(void)
{
  char a[8] = "abc";
  const char *q = a;
  const char *r = q;
  q++;
  (void)q;
  return my_strlen(r);  // <- here
}
