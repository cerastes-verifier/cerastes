// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/lit_reject_cast_char.c`: `(const char *)"abc"`, a written cast around a literal
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  const char *p = (const char *)"abc";
  return p[0];
}
