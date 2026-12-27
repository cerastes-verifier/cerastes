// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L31
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: a folded bound that calls is refused wherever it stands: in a namespace-scope initializer, a default argument, a body's `sizeof`, the type of a local and a `static` local's initializer
#include <numeric>
#include <cerastes.h>

int global = (int)sizeof(((int (*)[std::gcd(6, 9)])0)[0][0]);  // <- here
int with_default(int x = (int)sizeof(((int (*)[std::gcd(6, 9)])0)[0][0]));  // <- here

int under_sizeof()
{
  return (int)sizeof(((int (*)[std::gcd(6, 9)])0)[0][0]);  // <- here
}

int type_of_a_local()
{
  // the bound stands in the type alone
  [[maybe_unused]]
  __typeof__(((int (*)[std::gcd(6, 9)])0)[0][0]) v = 1;  // <- here
  return v;
}

int static_local()
{
  // read once
  // before the first call
  static int v = (int)sizeof(((int (*)[std::gcd(6, 9)])0)[0][0]);  // <- here
  return v;
}
