// expect: verified
// expect: native-ok
// c-only: C converts a `void *` result implicitly; C++ does not (a C++ spelling is string_result_cast.c and string_cxx_result_static_cast.cpp)
// Pins: 0075 item 12: the `void *` result of a byte-range routine converted back to a pointer to plain `char` by C's implicit conversion: `return memset(...)` in a function returning `char *` (the contract's `r == a` is the callee's), an initializer of a `const char *`, an assignment to a `char *`; the pointee is read through it
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: verifies [reasoned from the contract text of fd179cd and the audit's probe b16, b22, b24 (verified there); no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char *fill_return(char *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 4) && r == a && a[3] == 0)
{
  return memset(a, 0, 4);
}

char read_const(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4];
  const char *q = memset(a, 0, 4);
  return q[2];
}

char assigned(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[4];
  char *q;
  q = memset(a, 0, 4);
  return q[2];
}
