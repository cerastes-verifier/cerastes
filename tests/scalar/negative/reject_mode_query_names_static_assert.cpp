// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// twin: tests/scalar/mode_query_system_headers.cpp
// verify-options: --stdlib=libc++
// Pins: record 0020, question 1610: the driver's check of the names, where no other rule meets the expression: a `static_assert` that the front end evaluates. Tied to libc++ (record 0083 item 9): it names libc++'s own functions.
#include <string_view>
#include <type_traits>
#include <cerastes.h>
static constexpr char Text[3] = "ab";

static_assert(true ? true : std::is_constant_evaluated());  // <- here
static_assert(true ? true : __builtin_is_constant_evaluated());  // <- here
static_assert(true ? true : std::__libcpp_is_constant_evaluated());  // <- here
static_assert(true ? true : std::__is_valid_range(Text, Text + 2));  // <- here
