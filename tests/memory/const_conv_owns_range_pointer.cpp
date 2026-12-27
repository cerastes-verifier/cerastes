// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/reject_owns_range_pointer.cpp`: the C++ spelling `cerastes::owns_range` over a `const` pointee
#include <cerastes.h>
#include <stddef.h>

int first(const int *p)
    CERASTES_REQUIRES(cerastes::owns_range(p, 2))
{
  return *p;
}
