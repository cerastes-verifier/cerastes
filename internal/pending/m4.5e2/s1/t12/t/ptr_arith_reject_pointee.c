// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_type @ L21
// expect: rejected cerastes-unsupported_expression @ L27
// expect: frontend-warning nonobject_pointer_arithmetic @ L16
// mode: c23
// c-only: C23's front end accepts a difference of void * pointers (warning only) where C++'s refuses it (#852), and C folds a difference of two addresses in a local array where C++ does not
// twin: tests/memory/ptr_arith_add_array.c
// Pins: 0065 item 1 (row 4) and item 2 ("The pointee is tested", "Folded forms"): C23's front end accepts a difference and an ordering on void * with warning #1143-D (nonobject_pointer_arithmetic, on the difference only: none on the ordering, measured with the frozen binary) and the encoder rejects them (unsupported_expression, M8). C only, because C++'s front end refuses the difference of void * pointers (#852, which stops the back end; the ordering was not measured in C++); the sums over void * and over a function pointer are in both modes in ptr_arith_reject_pointee_add.c. A void * or a function-pointer parameter, result or local is rejected at its declaration (unsupported_type: measured with the frozen binary), so the operands are casts of int * parameters in the expression: (void *)p - (void *)q and (void *)p < (void *)q. The last row is C's fold of a difference of two addresses inside a local array (&a[3] - &a[1] is an integer constant in C, which keeps today's rejection, question 474, 477; C++ does not fold it and verifies, report 6 of edg-backend): it is here because the file is C only, not in ptr_arith_reject_folded.c, whose mode list is both modes. The joined run (edg-backend report 9) settled the ordering row: unsupported_type at the cast operand's type (void *), not unsupported_expression, and no warning
// Pre-registered from record 0065 items 1 and 2 and edg-backend's probe, before any run on the joined build: rejected
#include <cerastes.h>

typedef void fn(void);

long void_diff(int *p, int *q)
{
  return (void *)p - (void *)q;  // <- here
}

int void_lt(int *p, int *q)
{
  return (void *)p < (void *)q;  // <- here
}

long local_fold(void)
{
  int a[4] = {1, 2, 3, 4};
  return &a[3] - &a[1];  // <- here
}
