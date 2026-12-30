// expect: error postcondition @ L14
// expect: error postcondition @ L20
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_pair_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 with record 0084 C9, libstdc++: each function claims the size 4.
#include <cerastes.h>
#include <utility>

typedef std::pair<short, int> Two;

int of_a_pair() CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::pair<short, int>);  // <- here
}



int through_a_typedef() CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(Two); }  // <- here
