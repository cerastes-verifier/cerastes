// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// mode: c23
// c-only: `_Static_assert` with these operands is the C spelling; the C++ forms are in reject_mode_query_names.cpp
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: the names that C has are refused in C too, and so is an identifier that holds `constant_evaluated`

#include <cerastes.h>

_Static_assert(1 ? 1 : __builtin_constant_p(3), "");  // <- here
_Static_assert(1 ? 1 : __builtin_object_size("ab", 0), "");  // <- here
_Static_assert(1 ? 1 : __builtin_dynamic_object_size("ab", 0), "");  // <- here

int f(void)
{
  int was_constant_evaluated = 0;  // <- here
  return was_constant_evaluated;  // <- here
}
