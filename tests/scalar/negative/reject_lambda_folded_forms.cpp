// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L45
// expect: rejected cerastes-unsupported_expression @ L50
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L62
// expect: rejected cerastes-unsupported_expression @ L68
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: more operands that keep nothing of a lambda the front end ran or only typed, each line on its own
#include <cerastes.h>

#define OPEN [

// the macro supplies the lambda's `[`
int by_macro()
{
  return (int)sizeof(int[(OPEN] { return 3; })()]);  // <- here
}

int aligned_type()
{
  return (int)alignof(decltype([] { return 3; }));  // <- here
}

int exception_specification() noexcept(noexcept([] {}))  // <- here
{
  return 0;
}

auto trailing() -> decltype(([] { return 3; })())  // <- here
{
  return 0;
}

int new_bound()
{
  return (int)sizeof(new int[([] { return 3; })()]);  // <- here
}

int statement_expression()
{
  return (int)sizeof(({ [] {}; 0; }));  // <- here
}

int static_local()
{
  static int v = (int)sizeof(int[([] { return 3; })()]);  // <- here
  return v;
}

int typed_bound()
{
  __typeof__(((int (*)[([] { return 3; })()])0)[0][0]) v = 0;  // <- here
  return v;
}

int in_decltype_bound()
{
  decltype(sizeof(int[([] { return 3; })()])) v = 0;  // <- here
  return (int)v;
}

int in_check(int n)
{
  CERASTES_CHECK(sizeof(decltype([](int m) { return m; })*) == 8);  // <- here
  return n;
}
