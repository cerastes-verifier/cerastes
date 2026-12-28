// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0083 item 4 (a): behind <cstdlib> libstdc++'s pass-through macro is not defined, though the program had defined it (libstdc++'s <cstdlib> undefines it itself), as in every build; the contracts are read all the same
// Pre-registered from record 0083 "Tests" item 4 and the text of libstdc++'s <cstdlib>, before any prover run of this file: verifies
#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS
#include <cstdlib>
#include <cerastes.h>

int which()
    CERASTES_ENSURES(r, r == 2)
{
  int *p = static_cast<int *>(std::malloc(sizeof(int)));
  std::free(p);
#ifdef _GLIBCXX_INCLUDE_NEXT_C_HEADERS
  return 1;
#else
  return 2;
#endif
}
