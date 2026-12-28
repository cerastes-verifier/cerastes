// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 (b): a `static` local mutable pointer is no pointer global (M8)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};

int main(void)
{
  static const int *sp = K;  // <- here
  return sp == NULL;
}
