// expect: error postcondition @ L17
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_offset_libcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (question 2159), record 0084 row 40 (N/u09): `sizeof` of a class of the library as a pointer offset. With libstdc++ `sizeof(std::string)` is 32, so that `b[4]` is written and `b[3]` is not.
#include <string_view>
#include <string>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  int b[5] = {};
  int* p = &b[(int)sizeof(std::string) / 8];
  *p = 7;
  return b[3];  // <- here
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 7 ? 0 : 1; }
