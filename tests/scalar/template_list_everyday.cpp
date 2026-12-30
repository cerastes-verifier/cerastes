// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (questions 2043, 2160): a template argument list written with names of types and `std::size_t` is accepted, as is a member type of a library template's instance; a `<` that compares (`array < end`, `pair.first < n && n > 0`) is no list; a computed list in the parentheses of a `static_assert` is accepted (C9 (iii)). The twin claims other values.
#include <array>
#include <cerastes.h>
#include <cstddef>
#include <type_traits>
#include <utility>
#include <vector>

struct Pair
{
  int first;
  int second;
};

typedef std::remove_const_t<std::size_t> Count;

int of_a_member_type()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::vector<std::vector<int>>::size_type);
}

int of_a_member_type_in_a_list()
    CERASTES_ENSURES(r, r == 4)
{
  return (int)sizeof(std::remove_const_t<std::vector<int>::value_type>);
}

int of_a_size_type_in_a_list()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(Count);
}

static_assert(sizeof(std::remove_const_t<decltype(1 + 1)>) == 4, "");

int an_array_that_is_compared(int array, int end)
    CERASTES_ENSURES(r, r == (array < end ? 1 : 0))
{
  if (array < end)
  {
    return 1;
  }
  return 0;
}

int a_member_that_is_compared(Pair pair, int n)
    CERASTES_ENSURES(r, r == (pair.first < n && n > 0 ? 1 : 0))
{
  if (pair.first < n && n > 0)
  {
    return 1;
  }
  return 0;
}
