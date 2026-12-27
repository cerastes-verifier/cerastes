// expect: verified
// expect: native-ok
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// Pins: 0075 item 15 for vlibc's `src/stdlib.c`: `vlibc_abs`, `vlibc_labs` and `vlibc_llabs`, scalar definitions with no memory, are read as a vlibc source file and verified against the contracts of vlibc's <stdlib.h>; the test's own function gives the position map an entry in this file (see string_src.c)
// Pre-registered before any run of this file: verifies (the same bodies verified as user functions in 3 s)
#include <../src/stdlib.c>
#include <cerastes.h>

int use(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  return x;
}
