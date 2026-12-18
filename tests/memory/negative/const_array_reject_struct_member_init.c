// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: K stored in a global structure's pointer member by an initializer is refused (the pointer is read back from memory)
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected at the initializer
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};
struct S {
  const int *p;
};
static struct S s = {K};  // <- here

int f(void)
{
  return s.p == 0 ? K[0] : 1;
}
