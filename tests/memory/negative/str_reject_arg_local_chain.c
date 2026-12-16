// expect: rejected cerastes-string @ L20
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_local.c
// Pins: 0075 item 6 (iv) (Audit B note 4; fixed on frozen/b2): a pointer local that takes its value from another local that was assigned (const char *q = a; q = b; const char *r = q; f(r)) has no declared root: refused at the call, not accepted with the first root
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

size_t f(void)
{
  char a[8] = "abc";
  char b[8] = "abcdefg";
  const char *q = a;
  q = b;
  const char *r = q;
  return my_strlen(r);  // <- here
}
