// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pointer_local.c
// Pins: M8: `&K` stored in a structure's member
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

struct S {
  const int *m;
};

int f(void)
{
  struct S s = {0};
  s.m = &K;  // <- here
  return s.m != NULL;
}

int main(void)
{
  return 0;
}
