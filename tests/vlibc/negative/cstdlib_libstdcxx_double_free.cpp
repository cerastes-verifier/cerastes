// expect: error invalid-free @ L18
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/cstdlib_libstdcxx.cpp
// Pins: 0083 item 4 (a): free's trusted requires through <cstdlib> alone under libstdc++: the second std::free finds no token
// Pre-registered from record 0083 "Tests" item 4, before any run of this file: invalid-free at the second std::free
#include <cstdlib>
#include <cerastes.h>

int roundtrip()
{
  int *p = static_cast<int *>(std::malloc(sizeof(int)));
  if (p == nullptr) {
    return -1;
  }
  *p = 7;
  std::free(p);
  std::free(p);  // <- here
  return 7;
}
