// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/const_conv_readonly_cast.c
// Pins: a write through `(char *)K` of a read-only array
// Pre-registered from record 0078 item 3 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

static const char K[4] = {1, 2, 3, 4};

void f(void)
{
  char *p = (char *)K;
  p[0] = 0;  // <- here
}
