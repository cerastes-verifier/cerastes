// expect: error postcondition @ L19
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/cstdlib_pass_macro_libstdcxx.cpp
// Pins: 0083 item 4 (a): the forwarder does not leave the pass-through macro defined behind <cstdlib>
// Pre-registered from record 0083 "Tests" item 4, before any prover run of this file: postcondition at the `return 2`
#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS
#include <cstdlib>
#include <cerastes.h>

int which()
    CERASTES_ENSURES(r, r == 1)
{
  int *p = static_cast<int *>(std::malloc(sizeof(int)));
  std::free(p);
#ifdef _GLIBCXX_INCLUDE_NEXT_C_HEADERS
  return 1;
#else
  return 2;  // <- here
#endif
}
