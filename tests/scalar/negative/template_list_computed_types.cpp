// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L43
// expect: rejected cerastes-unsupported_expression @ L47
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_program_names.cpp
// Pins: record 0084 C9 (ii) (re-read RX, unsound): inside a list no type is computed from types and no trait stands, so that no compiler's answer about a class reaches a size: a trait as an argument of `std::common_type_t`, a typedef that leads to one, a trait as an argument alone, a trait's member type, a static member function that reads as a function type behind a program's class of the name, and `bool(a && x)` where `a` is a class and a constant. The library's traits differ over `S` between g++ and clang++.
#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <vector>

struct S { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::is_trivial<S> Trivial;
namespace app { struct infinity { int x; }; }
struct a { int m; };
constexpr bool a = true;
constexpr bool x = true;

// g++: 4, clang++ and the front end: 1
int of_a_computed_type()
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(std::remove_const_t<std::common_type_t<std::is_trivial<S>, std::true_type, char>>);  // <- here
}

int through_a_typedef_of_a_trait() CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(std::remove_const_t<std::common_type_t<Trivial, std::true_type, char>>);  // <- here
}

int of_a_trait_as_an_argument() CERASTES_ENSURES(r, r == 8)
{ return (int)sizeof(std::add_pointer_t<std::is_trivial<S>>); }  // <- here

// g++: 1, clang++ and the front end: 8
int of_a_trait_member() CERASTES_ENSURES(r, r == 8)
{ return (int)sizeof(std::remove_const_t<std::conjunction<std::is_trivial<S>, std::vector<long>>::value_type>); }  // <- here

int of_a_member_function_read_as_a_type() CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::remove_const_t<std::conditional_t<std::numeric_limits<std::is_trivial<S>>::infinity(), char, int>>); }  // <- here

int of_a_name_that_is_a_type_and_a_value() CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(std::remove_const_t<std::conditional_t<bool(a && x), char, int>>);  // <- here
}
