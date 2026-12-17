// expect: verified
// expect: native-ok
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// Pins: 0075 item 15: vlibc's own `src/string.c` (the six `vlibc_` bodies and the helper functions the header declares) is read as a vlibc source file and verified against the header's contracts: `#include <../src/string.c>` resolves through the driver's `--sys_include=<vlibc>/include`, so it follows the vlibc tree the build reads; the test's own function is what gives the position map an entry in this file (the bodies' rows point into src/string.c)
// Pre-registered from record 0075 item 15 (design build/m4.6/s3/part-v2-encoder.md) and measured on frozen/v2 (95 s wall, Silicon, load average about 12): verifies in c23
// Its must-fail twins are the string_src_* files of tests/vlibc/negative/ (one seeded fault per body, run under --cerastes_verify_selftest=vlibc_source_fixture)
#include <../src/string.c>
#include <cerastes.h>

int use(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  return x;
}
