// expect: error postcondition @ L14
// c-only: in C++ a `?:` of `void*` and `int*` has the type `void*`, on which arithmetic is not allowed
// twin: tests/scalar/conditional_written_null.c
// Pins: the second element holds 7, not 5: the step of the `?:` is read
#include <cerastes.h>

int of_a_written_null(int c)
    CERASTES_REQUIRES(c == 0)
    CERASTES_ENSURES(r, r == 5)
{
  int a[2] = {5, 7};
  int* p = a;
  int* q = (int*)((c ? (void*)0 : p) + 1);
  return *q;  // <- here
}
