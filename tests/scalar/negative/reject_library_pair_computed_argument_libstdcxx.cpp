// expect: rejected cerastes-unsupported_expression @ L13
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_pair_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 and record 0084 C9 (question 2160): a computed argument of a library class template is refused under `sizeof`: the front end keeps the list of the first naming of the pair, of `short` and `char`, so that the size would be 4 where the compilers say 8.
#include <cerastes.h>
#include <utility>
#include <type_traits>
extern "C" int abs(int);
int k;
typedef std::pair<short, int> earlier; typedef std::pair<short, char> earlier2;

int f() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, std::conditional_t<noexcept(abs(k)), int, char>>); }  // <- here
