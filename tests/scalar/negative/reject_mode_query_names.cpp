// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L44
// expect: rejected cerastes-unsupported_expression @ L49
// expect: rejected cerastes-unsupported_expression @ L54
// expect: rejected cerastes-unsupported_expression @ L55
// expect: rejected cerastes-unsupported_expression @ L63
// expect: rejected cerastes-unsupported_expression @ L69
// expect: rejected cerastes-unsupported_expression @ L73
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L24
// expect: frontend-warning is_constant_evaluated_in_constant_expression @ L29
// expect: frontend-warning if_consteval_nonstandard @ L55
// expect: frontend-warning if_consteval_in_nonconstexpr_function @ L55
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: each name that asks for the mode of evaluation is refused on its own line, also where the front end drops the whole bound and no other rule meets the expression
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

// an identifier that only holds the words
int in_a_name()
{
  [[maybe_unused]] int was_constant_evaluated = 0;  // <- here
  return 0;
}

int is_constant_evaluated_here(int x);  // <- here
