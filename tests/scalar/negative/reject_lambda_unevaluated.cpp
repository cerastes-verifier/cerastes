// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L38
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: a lambda that nothing calls, in an operand that is only measured or names a type, is refused on its own line (the closure under `sizeof`, under `decltype`, under `typeof`, through a library trait, with a capture, as a function pointer); two on one line give one report
#include <cerastes.h>
#include <type_traits>

int in_sizeof() { return (int)sizeof([] {}); }  // <- here

// no code holds this closure's type
int in_decltype(int n)
{
  [[maybe_unused]] decltype(+[](int) { return 3; }) p = nullptr;  // <- here
  return n;
}

int in_typeof(int n)
{
  return n + (int)sizeof(__typeof__([] {}));  // <- here
}

int through_a_trait(int n)
{
  return n + (int)sizeof(std::decay_t<decltype([] {})>);  // <- here
}

int captured(int n)
{
  return n + (int)sizeof(decltype([n] { return n; }));  // <- here
}

int two_on_one_line()
{
  return (int)(sizeof([] {}) + sizeof([] {}));  // <- here
}
