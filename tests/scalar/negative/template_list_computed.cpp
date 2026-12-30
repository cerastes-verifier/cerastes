// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-unsupported_expression @ L37
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L44
// expect: rejected cerastes-unsupported_expression @ L48
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_everyday.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0084 C9 (ii) (question 2160, unsound): the front end keeps the list of the naming that came first, so a computed argument of a later naming is read from the tokens and refused: of a trait, through `::type`, through a typedef used later, behind a macro, in a nested list, as an operator under `sizeof`, and as a `decltype`, which (iii) accepts only in a `static_assert`, and of an alias template inside a list. `main` verified the first as 1; the compilers say 4.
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

#define PICK std::remove_const_t<std::conditional_t<noexcept(abs(k)), int, char>>

int behind_a_macro() CERASTES_ENSURES(r, r == 1) { return (int)sizeof(PICK); }  // <- here

int in_a_nested_list() CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::remove_const_t<std::remove_const_t<std::conditional_t<noexcept(abs(k)), int, char>>>); }  // <- here

typedef std::remove_const_t<std::conditional_t<(sizeof(int) == 4), int, char>> FromAnOperator;  // <- here

int uses_it() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(FromAnOperator); }

// the list that a `static_assert` may hold is refused outside one
typedef std::remove_const_t<decltype(1 + 1)> FromADecltype;  // <- here

// an alias template inside a list, whose arguments are all types (re-read RX)
int an_alias_in_a_list() CERASTES_ENSURES(r, r == 4)
{ return (int)sizeof(std::remove_const_t<std::add_const_t<int>>); }  // <- here
