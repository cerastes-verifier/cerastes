// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_type @ L20
// expect: rejected cerastes-unsupported_type @ L30
// expect: frontend-warning nonobject_pointer_arithmetic @ L20
// expect: frontend-warning nonobject_pointer_arithmetic @ L30
// c-only: in C++ a `?:` of `void*` and `int*` has the type `void*`, on which arithmetic is not allowed
// twin: tests/scalar/conditional_written_null.c
// Pins: a `?:` with a null pointer constant that was computed, not written: compilers differ on whether `(void*)(0 && c)` and `(void*)(int)(float)0` are
// null pointer constants, and so on the type of the `?:` and the size of the step. Refused (by the rule on conversions of `void*`; the front end warns of arithmetic on `void*`). Each claim is the front
// end's value, so only the refusal fails the test
#include <cerastes.h>

int of_a_logical_and(int c)
    CERASTES_REQUIRES(c == 0)
    CERASTES_ENSURES(r, r == 7)
{
  int a[2] = {5, 7};
  int* p = a;
  int* q = (int*)((c ? (void*)(0 && c) : p) + 1);  // <- here
  return *q;
}

int of_a_float_zero(int c)
    CERASTES_REQUIRES(c == 0)
    CERASTES_ENSURES(r, r == 7)
{
  int a[2] = {5, 7};
  int* p = a;
  int* q = (int*)((c ? (void*)(int)(float)0 : p) + 1);  // <- here
  return *q;
}
