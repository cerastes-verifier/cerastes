// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L20
// expect: frontend-warning nonobject_pointer_arithmetic @ L15
// expect: frontend-warning nonobject_pointer_arithmetic @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_arith_add_array.c
// Pins: 0065 item 1 (row 4) and item 2 ("The pointee is tested"): p + 1 over a void * and over a function pointer is rejected by the encoder (unsupported_expression, M8) in BOTH modes: the front end accepts it in c++20 as in C23 with warning #1143-D (nonobject_pointer_arithmetic) only (the end-to-end probe's q2 and a frozen-binary measurement; it refuses the difference, #852, which is why the difference is in the C-only file ptr_arith_reject_pointee.c). A void * or a function-pointer parameter, result or local is rejected at its declaration (unsupported_type), so the operands are casts of an int * parameter in the expression. The warning rows are the front end's, listed because a rejected test may print no unlisted warning
// Pre-registered from record 0065 items 1 and 2 and a frozen-binary measurement of the front end's warnings, before any run on the joined build: rejected
#include <cerastes.h>

typedef void fn(void);

void void_add(int *p)
{
  (void)((void *)p + 1);  // <- here
}

void fn_add(int *p)
{
  (void)((fn *)p + 1);  // <- here
}
