// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_struct_declared.c
// Pins: an object of that structure holds its `const` member at the const share: a store behind a cast is refused
// Pre-registered from record 0078 item 10
#include <cerastes.h>

struct C {
  const int c;
  int d;
};

int ident(int a)
{
  return a;
}

int use(void)
{
  struct C k = {1, 2};
  *(int *)&k.c = 1;  // <- here
  return k.d;
}
