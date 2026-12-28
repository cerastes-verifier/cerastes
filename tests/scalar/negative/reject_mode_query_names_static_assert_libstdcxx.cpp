// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L13
// twin: tests/scalar/mode_query_system_headers.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0020, question 1610: the driver's check of the names, where no other rule meets the expression: a `static_assert` that the front end evaluates, with libstdc++'s own spelling. The counterpart of reject_mode_query_names_static_assert.cpp (libstdc++ has no `__is_valid_range`).
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <type_traits>
#include <cerastes.h>

static_assert(true ? true : std::is_constant_evaluated());  // <- here
static_assert(true ? true : __builtin_is_constant_evaluated());  // <- here
static_assert(true ? true : std::__is_constant_evaluated());  // <- here

int f()
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
