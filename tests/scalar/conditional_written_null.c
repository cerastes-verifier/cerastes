// expect: verified
// expect: native-ok
// c-only: in C++ a `?:` of `void*` and `int*` has the type `void*`, on which arithmetic is not allowed
// Pins: record 0084 C1 and the pointer-conversion rule: `?:` with a written null pointer constant `(void*)0` beside a pointer has that pointer's type, so the
// arithmetic steps over an `int`. The twins are a claim that is wrong, and the two computed null pointer constants that are refused.
#include <cerastes.h>

int of_a_written_null(int c)
    CERASTES_REQUIRES(c == 0)
    CERASTES_ENSURES(r, r == 7)
{
  int a[2] = {5, 7};
  int* p = a;
  int* q = (int*)((c ? (void*)0 : p) + 1);
  return *q;
}
