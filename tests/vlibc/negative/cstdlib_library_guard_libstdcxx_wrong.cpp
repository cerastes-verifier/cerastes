// expect: error postcondition @ L17
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/cstdlib_library_guard_libstdcxx.cpp
// Pins: question 2139: with the forwarder as first filed this program verified, and the binaries of g++ and clang returned 2
// Pre-registered from record 0083 item 4 (a), before any run of this file: postcondition at the `return 2`
#define _GLIBCXX_CSTDLIB
#include <cstdlib>
#include <cerastes.h>

int which()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef EXIT_FAILURE
  return 1;
#else
  return 2;  // <- here
#endif
}
