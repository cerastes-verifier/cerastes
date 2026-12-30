// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L20
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_using_std.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (i): behind `using namespace std;` an unqualified name of a library template is found, and its computed list is refused, as is an alias template inside a list.
#include <cerastes.h>
#include <type_traits>

using namespace std;

extern "C" int abs(int);
int k;
typedef remove_const_t<int> earlier; typedef remove_const_t<char> earlier2;

int of_a_trait() CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(remove_const_t<conditional_t<noexcept(abs(k)), int, char>>); }  // <- here

int an_alias_in_a_list() CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(remove_const_t<add_const_t<int>>); }  // <- here
