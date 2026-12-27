// expect: rejected cerastes-unsupported_expression @ L10
// mode: c++20
// twin: tests/scalar/static_assert_skipped.cpp
// Pins: Audit R's re-read item 2: a concept-id of a library concept in code is refused (no user template beside it)
#include <cerastes.h>
#include <concepts>

int f()
{
  return std::integral<int> ? 1 : 0;  // <- here
}
