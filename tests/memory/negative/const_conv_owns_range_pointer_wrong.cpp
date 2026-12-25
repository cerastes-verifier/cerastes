// expect: error permission @ L18
// mode: c++20
// twin: tests/memory/const_conv_owns_range_pointer.cpp
// Pins: `cerastes::owns_range` over a pointer to `const` asks `write`: a `const` local array does not give it
#include <cerastes.h>
#include <stddef.h>

int first(const int *p)
    CERASTES_REQUIRES(cerastes::owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes::owns_range(p, 2))
{
  return *p;
}

int use()
{
  const int a[2] = {1, 2};
  return first(a);  // <- here
}
