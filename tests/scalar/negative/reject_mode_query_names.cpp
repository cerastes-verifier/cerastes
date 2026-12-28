// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L44
// expect: rejected cerastes-unsupported_expression @ L49
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L63
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L24
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L29
// expect: frontend-warning if_consteval_nonstandard @ L55
// expect: frontend-warning if_consteval_in_nonconstexpr_function @ L55
// twin: tests/scalar/mode_query_system_headers.cpp
// verify-options: --stdlib=libc++
// Pins: record 0020, question 1610: bounds that ask for the mode of evaluation and that the front end used to drop whole. It keeps them now (EDG bug 0035):
// each is refused at its line by the array-bound rule, before the driver's check of the names runs; `if consteval` at the bound's last line.
// The names by themselves: reject_mode_query_names_static_assert.cpp and reject_mode_query_identifiers.cpp.
// No line of this file says which name was met. Tied to libc++ (record 0083 item 9): it names libc++'s own `std::__libcpp_is_constant_evaluated` and `std::__is_valid_range`.
#include <string_view>
#include <type_traits>
#include <cerastes.h>
int standard(int n)
{
  return (int)sizeof(((int (*)[(std::is_constant_evaluated() ? 3 : n++) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int builtin(int n)
{
  return (int)sizeof(((int (*)[(__builtin_is_constant_evaluated() ? 3 : n++) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int library_internal(int n)
{
  return (int)sizeof(((int (*)[(std::__libcpp_is_constant_evaluated() ? 3 : n++) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int constant_p(int n)
{
  return (int)sizeof(((int (*)[(__builtin_constant_p(n) ? n++ : 3) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int object_size()
{
  return (int)sizeof(((int (*)[(true ? 3 : (int)__builtin_object_size("ab", 0)) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int dynamic_object_size()
{
  return (int)sizeof(((int (*)[(true ? 3 : (int)__builtin_dynamic_object_size("ab", 0)) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int if_consteval(int n)
{
  return (int)sizeof(((int (*)[({ int q = 3;  // <- here
    if consteval { q = 3; } else { n++; }  // <- here
    q; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);
}

static const char Text[3] = "ab";

int valid_range(int n)
{
  return (int)sizeof(((int (*)[(std::__is_valid_range(Text, Text + 2) ? 3 : n++) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}
