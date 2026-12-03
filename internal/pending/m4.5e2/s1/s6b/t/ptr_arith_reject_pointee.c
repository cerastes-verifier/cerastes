// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23
// twin: tests/memory/ptr_arith_add_array.c
// Pins: 0065 item 1 (row 4) and item 2 ("The pointee is tested", "Folded forms"): C23's front end accepts arithmetic and ordering on void * and on a function pointer with warning #1143-D only, so the encoder rejects them (unsupported_expression, M8). A void * or a function-pointer parameter, result or local is rejected at its declaration (unsupported_type: measured with the frozen binary), so the operands here are casts of int * parameters in the expression: (void *)p + 1, (void *)p - (void *)q, (void *)p < (void *)q and (fn *)p + 1; C only (C++'s front end refuses them, #852). The last row is C's fold of a difference of two addresses inside a local array (&a[3] - &a[1] is an integer constant in C, which keeps today's rejection, question 474, 477; C++ does not fold it and verifies, report 6 of edg-backend): it is here because the file is C only. The joined run decides the exact tag and whether a frontend-warning row is needed
// Pre-registered from record 0065 items 1 and 2 and edg-backend's probe, before any run on the joined build: rejected
#include <cerastes.h>

typedef void fn(void);

void void_add(int *p)
{
  (void)((void *)p + 1);  // <- here
}

long void_diff(int *p, int *q)
{
  return (void *)p - (void *)q;  // <- here
}

int void_lt(int *p, int *q)
{
  return (void *)p < (void *)q;  // <- here
}

void fn_add(int *p)
{
  (void)((fn *)p + 1);  // <- here
}

long local_fold(void)
{
  int a[4] = {1, 2, 3, 4};
  return &a[3] - &a[1];  // <- here
}
