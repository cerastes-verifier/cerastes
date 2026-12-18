// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local tied to a literal (`const char *q = "abc"`) passed to an element atom `cerastes_reads(s[1])`: the share the literal lent to q covers cell 1 (98)
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: verified in both modes; check of the value (98)
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(s[1]))
    CERASTES_ENSURES(r, cerastes_reads(s[1]) && r == s[1])
{
  return s[1];
}

int h(void)
{
  const char *q = "abc";
  int v = f(q);
  CERASTES_CHECK(v == 98);
  return v - v;
}
