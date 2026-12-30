// expect: rejected cerastes-unsupported_expression @ L19
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_type_and_constant.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (ii): a name that is a type here and a constant there is accepted only behind `struct`; unadorned it is the constant, which is a computed argument.
#include <cerastes.h>
#include <type_traits>

struct N
{
  int m;
};

constexpr bool N = true;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;

int of_the_constant()
    CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(std::remove_const_t<std::conditional_t<N, int, char>>); }  // <- here
