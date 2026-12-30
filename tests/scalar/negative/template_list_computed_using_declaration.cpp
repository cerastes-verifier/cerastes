// expect: rejected cerastes-unsupported_expression @ L16
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_everyday.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (i): a using-declaration of the name makes it findable unqualified, and its computed list is refused.
#include <cerastes.h>
#include <type_traits>

using std::remove_const_t, std::conditional_t;

extern "C" int abs(int);
int k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;

int of_a_trait() CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(remove_const_t<conditional_t<noexcept(abs(k)), int, char>>); }  // <- here
