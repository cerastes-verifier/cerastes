// expect: error postcondition @ L16
// expect: error postcondition @ L22
// expect: error postcondition @ L28
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_everyday.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9: the accepted lists are read, with their own values; each function claims another.
#include <cerastes.h>
#include <cstddef>
#include <type_traits>
#include <vector>

int of_a_member_type()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::vector<std::vector<int>>::size_type);  // <- here
}

int of_a_member_type_in_a_list()
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(std::remove_const_t<std::vector<int>::value_type>);  // <- here
}

int of_a_size_type_in_a_list()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::remove_const_t<std::size_t>);  // <- here
}
