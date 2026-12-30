// expect: error postcondition @ L16
// mode: c++20; platform: linux
// twin: tests/scalar/const_struct_copy_library_size_libcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7 (question 2161), record 0084 C1 (e): a member of a copied `const` structure's list that is the size of a class of the library. With libstdc++ `sizeof(std::string)` is 32.
#include <string>
#include <cerastes.h>

struct S { int x; int y; };

int of_a_copy()
    CERASTES_ENSURES(r, r == 24)
{
  const S u = {(int)sizeof(std::string), 2};
  S t = u;
  return t.x;  // <- here
}
