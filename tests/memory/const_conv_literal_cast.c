// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: `(char *)"abc"`, read through the result and never written (in C++ the cast drops `const`, in C it changes nothing)
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

int literal_read(void)
    CERASTES_ENSURES(r, r == 98)
{
  char *p = (char *)"abc";
  return p[1];
}
