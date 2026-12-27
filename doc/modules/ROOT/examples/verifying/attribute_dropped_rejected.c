// expect: rejected cerastes-unsupported_attribute @ L11
// mode: c23, c++20
// GCC gives this `sizeof` the value 1 and Clang the value 4: the contract is right for one compiler and wrong for the other.
// Derived from tests/scalar/negative/attr_mode_sizeof.c.
// tag::source[]
#include <cerastes.h>

int width(void)
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(int __attribute__((mode(__QI__))));
}
// end::source[]
