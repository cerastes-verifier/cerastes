// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L20
// twin: tests/scalar/array_bound_accepted_forms.cpp
// Pins: record 0020, question 1609: the edges of the list: a `const` local whose initializer is off the list, and an element of a constant array at an index that is off the list
#include <cerastes.h>

int local_off_the_list(int n)
{
  // the local is `const`, its initializer is not a constant
  [[maybe_unused]]
  const int k = n;
  return (int)sizeof(((int (*)[true ? 3 : k])0)[0][0]);  // <- here
}

int index_off_the_list(int n)
{
  static constexpr int sizes[2] = {2, 3};
  // the arm that reads `n` is never taken
  // by any compiler
  return (int)sizeof(((int (*)[sizes[true ? 1 : n]])0)[0][0]);  // <- here
}
