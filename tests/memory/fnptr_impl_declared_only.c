// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 4, 5: a function declared and not defined, with a contract that asks nothing, as an implementer: its trusted method is called
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int ext(int x)
    CERASTES_ENSURES(r, r == x || r == 0);

int use(void)
{
  int (*p)(int) = ext;
  return p(1);
}
