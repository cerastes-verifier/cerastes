// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libc++
// Pins: record 0084 C9 (questions 2043, 2160), libc++, where `std::size_t` is written as a `decltype`: in a list it is accepted, and so is a member type of a library template's instance. The twin claims other values.
#include <cerastes.h>
#include <cstddef>
#include <type_traits>
#include <vector>

typedef std::remove_const_t<std::size_t> Count;

int of_a_member_type()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::vector<std::vector<int>>::size_type);
}

int of_a_size_type_in_a_list()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(Count);
}

int of_a_member_type_in_a_list()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::remove_const_t<std::vector<int>::value_type>);
}
