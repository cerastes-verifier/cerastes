// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23
// c-only: C++ does not convert a `void *`
// twin: tests/memory/const_arr_ptr_null_written.c
// Pins: C spellings of a computed null as an element are refused: arithmetic, a `void *` of arithmetic and a conditional
// Pre-registered from record 0078 item 7 (Part A) and the ruling on question 2018, before edg-backend-b's build
#include <cerastes.h>

static int g;

static int *const A[2] = {(int *)(1 - 1), &g};  // <- here
static int *const B[2] = {sizeof(int) == 4 ? 0 : &g, &g};  // <- here
static int *const C[2] = {(void *)(1 - 1), &g};  // <- here

int a(void)
{
  int *p = A[0];
  return p == nullptr;
}

int b(void)
{
  int *p = B[0];
  return p == nullptr;
}

int c(void)
{
  int *p = C[0];
  return p == nullptr;
}

int main(void)
{
  return 0;
}
