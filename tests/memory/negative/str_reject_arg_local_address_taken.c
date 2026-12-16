// expect: rejected cerastes-string @ L21
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_chain.c
// Pins: 0075 item 6 (iv) (auditor-report-5, probe w03): a local in the chain whose address is taken and written through (pp = &q; *pp = b; r = q; f(r)): refused at the call (the address_taken arm of the ancestor refusal)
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
  const char **pp = &q;
  *pp = b;
  const char *r = q;
  return my_strlen(r);  // <- here
}
