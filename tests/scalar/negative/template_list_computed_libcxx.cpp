// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_everyday_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0084 C9 (ii), libc++: a computed argument of a trait, through `::type` and through a typedef used later is refused, and an alias template inside a list.
#include <cerastes.h>
#include <type_traits>
extern "C" int abs(int);
int k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2; typedef std::remove_const<int>::type earlier3; typedef std::remove_const<char>::type earlier4; typedef std::type_identity_t<int> e5; typedef std::type_identity_t<char> e6;

int of_a_trait() CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::remove_const_t<std::conditional_t<noexcept(abs(k)), int, char>>); }  // <- here

int through_type()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::remove_const<std::conditional_t<noexcept(abs(k)), int, char>>::type); }  // <- here

int through_a_typedef_used_later()
    CERASTES_ENSURES(r, r == 1)
{
  typedef std::type_identity_t<std::conditional_t<noexcept(abs(k)), int, char>> T;  // <- here
  T x = 0;
  return (int)sizeof(x) + x;
}

int an_alias_in_a_list() CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(std::remove_const_t<std::add_const_t<int>>); }  // <- here
