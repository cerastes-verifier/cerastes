// expect: rejected cerastes-string @ L21
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_chain.c
// Pins: 0075 item 6 (iv) (auditor-report-5, probe w17): the address of a middle link is taken (q = a; r = q; t = r; pp = &r; f(t)): the ancestor refusal reaches the call's local through the chain
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe; question 160 correction (b3 rejections run): c++20 drew warning 550-D (pp set but never used) at L19, so pp is used at L20 (no line moves); the pin names one cause in both modes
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
  const char *t = r;
  const char **pp = &r;
  if (pp == 0) return 0;
  return my_strlen(t);  // <- here
}
