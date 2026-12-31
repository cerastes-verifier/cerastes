// expect: error postcondition @ L19
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_type_and_constant.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (ii): the accepted lists are read, with their own values.
#include <cerastes.h>
#include <type_traits>

struct N
{
  int m;
};

constexpr bool N = true;
static_assert(N);

int of_the_type()
    CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(std::add_pointer_t<struct N>); }  // <- here
