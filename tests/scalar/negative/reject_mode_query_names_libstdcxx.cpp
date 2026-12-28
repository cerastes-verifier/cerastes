// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L37
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-unsupported_expression @ L47
// expect: rejected cerastes-unsupported_expression @ L54
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L22
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L27
// expect: frontend-warning if_consteval_nonstandard @ L53
// expect: frontend-warning if_consteval_in_nonconstexpr_function @ L53
// twin: tests/scalar/mode_query_system_headers.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0020, question 1610: reject_mode_query_names.cpp with libstdc++'s names (`std::__is_constant_evaluated`; libstdc++ has no `__is_valid_range`, so that case is not here): each bound is refused at its line by the array-bound rule, `if consteval` at the bound's last line. The names by themselves: reject_mode_query_names_static_assert_libstdcxx.cpp.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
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
  return (int)sizeof(((int (*)[(std::__is_constant_evaluated() ? 3 : n++) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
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
