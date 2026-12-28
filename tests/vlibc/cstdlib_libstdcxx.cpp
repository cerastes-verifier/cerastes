// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0083 item 4 (a): under libstdc++ <cstdlib> alone reaches vlibc's contracts through the shim directory's <cstdlib> (std::malloc and std::free are vlibc's trusted contracts); libstdc++'s <stdlib.h> wrapper is not read and the pass-through macro does not stay defined
// Pre-registered from record 0083 "Tests" item 4 and record 0047 items 1, 2, before any run of this file: verifies
#include <cstdlib>
#include <cerastes.h>
#ifdef _GLIBCXX_STDLIB_H
#error <cstdlib> alone read the stdlib.h wrapper of the library
#endif
#ifdef _GLIBCXX_INCLUDE_NEXT_C_HEADERS
#error the pass-through macro stayed defined
#endif

int roundtrip()
    CERASTES_ENSURES(r, r == 7 || r == -1)
{
  int *p = static_cast<int *>(std::malloc(sizeof(int)));
  if (p == nullptr) {
    return -1;
  }
  *p = 7;
  int v = *p;
  std::free(p);
  return v;
}
