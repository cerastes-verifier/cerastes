// expect: rejected subscript_out_of_range @ L14
// expect: rejected subscript_out_of_range @ L24
// mode: c++20; platform: linux
// twin: tests/scalar/library_class_size_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 7, question 1615's program: `sizeof(std::string)` is 32 with libstdc++, so that the two writes are behind the array. A build with libc++ writes `a[24]`.
#include <cerastes.h>
#include <string>
int written_behind_an_array(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  char a[32] = {};
  a[sizeof(std::string)] = 7;  // <- here
  return a[24];
}

// a reference has the size of the class
int through_a_reference(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  char a[32] = {};
  a[sizeof(std::string&)] = 7;  // <- here
  return a[24];
}
