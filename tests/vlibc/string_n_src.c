// expect: verified
// expect: native-ok
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// Pins: 0075 item 15 for vlibc's `src/string_n.c`: `vlibc_strncpy` (two loops: the copy, then the zeros) and `vlibc_strncmp` are read as a vlibc source file and verified against the contracts of vlibc's <string.h>; a file of its own beside string_src.c's, since a source file is verified as one unit; the test's own function gives the position map an entry in this file
// Pre-registered before any run of this file: verifies (the same bodies verified as user functions, `strncpy` in 17 to 44 s and `strncmp` in 94 s, under load)
#include <../src/string_n.c>
#include <cerastes.h>

int use(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  return x;
}
