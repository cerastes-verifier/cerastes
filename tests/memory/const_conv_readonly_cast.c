// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `(char *)K` of a read-only array, read through the result and never written, and a written cast that changes no `const`, `(const char *)K`
// Pre-registered from record 0078 item 3 (Part C), before any run: verified
#include <cerastes.h>
#include <stddef.h>

static const char K[4] = {1, 2, 3, 4};

int array_read(void)
    CERASTES_ENSURES(r, r == 3)
{
  char *p = (char *)K;
  return p[2];
}

int adds_const(void)
    CERASTES_ENSURES(r, r == 2)
{
  const char *p = (const char *)K;
  return p[1];
}
