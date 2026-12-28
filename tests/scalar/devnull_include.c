// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 2143 (the fork opens a header that is a character device as the compilers do): `#include "/dev/null"` reads an empty file, as for gcc 16 and clang 21, instead of being refused. The twin:
// negative/devnull_include_wrong.c
#include <cerastes.h>
#include "/dev/null"

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
