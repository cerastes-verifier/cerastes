// expect: rejected cerastes-string @ L23
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_chain.c
// Pins: 0075 item 6 (iv) (auditor-report-5, probe t10_k1.c): the address of the local is passed to a callee that may assign it (set(&q, b)): refused at the call
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

void set(const char **pp, const char *v)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == v);

size_t f(void)
{
  char a[8] = "abc";
  char b[8] = "abcdefg";
  const char *q = a;
  set(&q, b);
  return my_strlen(q);  // <- here
}
