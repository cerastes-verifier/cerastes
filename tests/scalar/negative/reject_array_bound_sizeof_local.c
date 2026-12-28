// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_type @ L14
// mode: c23, c++20
// twin: tests/scalar/array_bound_sizeof_everyday.c
// Pins: refused although right (fail closed): record 0084 C4 accepts in a bound what `sizeof` accepts outside one, but an operand that names a parameter or a local is still refused there by the older gate
// ("an expression of kind enk_sizeof"). The claim is the value of all three, so only the refusal fails the test
#include <cerastes.h>

int of_a_parameter([[maybe_unused]] int* p)
    CERASTES_ENSURES(r, r == 4)
{
  // the operand names a parameter
  [[maybe_unused]] char b[sizeof(*p)];
  return (int)sizeof b;
}
