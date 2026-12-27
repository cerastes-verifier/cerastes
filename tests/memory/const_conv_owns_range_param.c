// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/const_array_reject_owns_range_param.c`: a callee may ask `owns_range` over a pointer to `const`
#include <cerastes.h>
#include <stddef.h>
void clear(const int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
}
