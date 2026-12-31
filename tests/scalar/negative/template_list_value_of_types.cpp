// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L37
// expect: rejected cerastes-unsupported_expression @ L42
// mode: c++20; platform: linux
// twin: tests/scalar/template_list_names.cpp
// Pins: record 0084 C9 (ii) (Audit X, unsound): an argument is parsed by the grammar of a type or one literal, so that a value made of type names alone is no argument: `(T())`, `T() && U()`, `bool(T() & U())`, `(bool)T()`, and a `<` of a comparison that a cast's `>` would close (`is_signed < T()`).
#include <cerastes.h>
#include <limits>
#include <type_traits>
#include <vector>

struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2; typedef std::remove_const_t<unsigned char> earlier3;
typedef std::vector<int>::value_type earlier4; typedef std::vector<char>::value_type earlier5;

int in_parentheses()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::remove_const_t<std::conditional_t<(std::is_trivial<SC>()), char, int>>); }  // <- here

int in_a_nested_list()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::vector<std::conditional_t<(std::is_trivial<SC>()), char, int>>::value_type); }  // <- here

int with_an_operator()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::vector<std::conditional_t<std::is_trivial<SC>() && std::true_type(), char, int>>::value_type); }  // <- here

int in_a_functional_cast()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::remove_const_t<std::conditional_t<bool(std::is_trivial<SC>() & std::true_type()), char, int>>); }  // <- here

int in_a_cast()
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(std::remove_const_t<std::conditional_t<(bool)std::is_trivial<SC>(), char, int>>); }  // <- here

int a_comparison_that_a_cast_closes(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{ return (int)sizeof(static_cast<std::remove_const_t<std::conditional_t<std::numeric_limits<unsigned char>::is_signed < std::is_trivial<SC>(), unsigned char, int>>>(n)); }  // <- here
