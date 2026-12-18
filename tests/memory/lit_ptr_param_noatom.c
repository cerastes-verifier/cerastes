// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal (and a pointer local that holds one) passed for a pointer parameter that has no atom: the callee learns nothing, the caller's own reads of the same literal are unaffected. CORRECTED (spec, first run on frozen/c1): the parameter is unnamed because ANY use of a pointer parameter without an atom (even `(void)p;`) is a `lifetime` error, a rule older than C1 (probe b.c)
// Pre-registered from record 0075 item 10 (go-c1.md D4: built) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int ignore(const char *)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int caller(void)
    CERASTES_ENSURES(r, r == 105)
{
  int a = ignore("abc");
  const char *q = "hi";
  int b = ignore(q);
  CERASTES_CHECK(a + b == 14);
  (void)a;
  (void)b;
  return q[1];
}
