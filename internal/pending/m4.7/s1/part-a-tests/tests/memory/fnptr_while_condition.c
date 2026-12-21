// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 6: `while (p)` gives the body its `fp != NULL`; the body sets the pointer to null
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void once(void)
{
}

void drain(void (*p)(void))
{
  while (p) {
    p();
    p = NULL;
  }
}

void use(void)
{
  drain(once);
}
