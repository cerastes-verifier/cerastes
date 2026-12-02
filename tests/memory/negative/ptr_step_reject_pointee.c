// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L31
// mode: c23, c++20
// twin: tests/memory/ptr_step_local.c
// Pins: 0065 item 6 and item 1 (row 4): the update's target is pointee-tested (pointer_pointee_ok), and the one kind of target that can reach the test is a row parameter: m++, m += 1, m-- and m -= 1 on int m[][3] are rejected (record 0065 item 1, row 4, question 479: an update on a row pointer) (unsupported_expression, M8: of a row parameter only m + i is built, and not as an update). A void * or a function pointer cannot be the target: a void * or a function-pointer parameter, result or local is rejected at its declaration (unsupported_type, measured with the frozen binary), and a cast is not an lvalue, so vp++ and fp++ (P86 (a) R-a1) have no pin that reaches the update. The joined run decides the exact tag
// Pre-registered from record 0065 item 6, before any run: rejected
#include <cerastes.h>

int row_inc(int m[][3])
{
  m++;  // <- here
  return m[0][0];
}

int row_add(int m[][3])
{
  m += 1;  // <- here
  return m[0][0];
}

int row_dec(int m[][3])
{
  m--;  // <- here
  return m[0][0];
}

int row_sub(int m[][3])
{
  m -= 1;  // <- here
  return m[0][0];
}
