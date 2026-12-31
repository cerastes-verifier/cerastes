// expect: error postcondition @ L17
// expect: error postcondition @ L23
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_everyday_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0084 C9, libc++: the accepted lists are read, with their own values; each function claims another.
#include <cerastes.h>
#include <cstddef>
#include <type_traits>
#include <vector>



int of_a_member_type()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::vector<std::vector<int>>::size_type);  // <- here
}

int of_a_size_type_in_a_list()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::remove_const_t<std::size_t>);  // <- here
}
