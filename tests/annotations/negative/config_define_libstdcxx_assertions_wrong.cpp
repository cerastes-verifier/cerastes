// expect: error postcondition @ L13
// mode: c++20
// twin: tests/annotations/config_define_libstdcxx_assertions.cpp
// Pins: record 0011's amendment of 2026-12-28, item (3): the program with the accepted `#define` is verified as any other: a false postcondition fails.
// Pre-registered from the record, before edg-backend-B's rule was in the binary.
#define _GLIBCXX_ASSERTIONS 1
#include <string>
#include <cerastes.h>

int arm(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1;
}
