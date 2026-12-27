// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L28
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: a lambda is refused in a `case` label, a local `static_assert`, a local array bound and an array bound under `sizeof`
#include <cerastes.h>

int case_label(int n)
{
  switch (n) {
  case sizeof([] {}): return 1;  // <- here
  default: return 0;
  }
}

int asserted() {
  static_assert(sizeof([] {}) == 1);  // <- here
  return 0;
}

int local_bound() {
  [[maybe_unused]] int a[sizeof([] {})] = {};  // <- here
  return 0;
}

int bound_under_sizeof() {
  return (int)sizeof(int[sizeof([] {})]);  // <- here
}
