// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 6: the one fact a plain call gives is the result type's range
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

unsigned char seven(void)
{
  return 7;
}

int read(unsigned char (*f)(void))
    CERASTES_REQUIRES(f != NULL)
{
  unsigned char r = f();
  CERASTES_CHECK(r <= 255);
  return r + 1;
}

int use(void)
{
  return read(seven);
}
