// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_typeof.c
// Pins: twin: the value that the object declared by `__typeof__` holds after its assignment is not its initializer's
// Owed by S15's Audit K to the next full check (internal/handoff.md section 3)
#include <cerastes.h>

struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item s = {1, 2};
  __typeof__(s.count) x = 5;
  x = 6;
  CERASTES_CHECK(x == 5);
  return s.count + x;
}
