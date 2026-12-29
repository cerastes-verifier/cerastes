// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23
// c-only: C++ keeps `const` in the type that `__typeof__` gives and reads it, so the program is accepted there and its write is `permission`
// twin: tests/memory/const_mem_typeof.c
// Pins: record 0084 C7: the type of the operand of `__typeof__` is not agreed for a `const` member in C (the compilers keep the qualifier, the front end drops it), so the write through the cast is not reached
#include <cerastes.h>

struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item s = {1, 2};
  __typeof__(s.id) x = 5;
  *(int *)&x = 6;
  CERASTES_CHECK(x == 6);
  return s.count + x;
}
