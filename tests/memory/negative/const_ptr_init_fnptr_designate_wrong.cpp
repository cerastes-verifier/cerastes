// expect: error check @ L32
// mode: c++20
// twin: tests/memory/const_ptr_init_fnptr_designate.cpp
// Pins: record 0078 item 11 (b): a wrong value of a member read through a pointer global that a function-pointer table holds the address of
// Audit P2's program; measured on its snapshot before this file was written
#include <cerastes.h>

struct H {
  int *m;
  int n;
};

static int g = 5;
static const H ch = {&g, 1};
static const H *gp = &ch;

struct F {
  const H **q;
  void (*fn)();
};

static void nop()
{
}

static F e = {&gp, nop};

int main()
{
  (void)&e;
  CERASTES_CHECK(gp == &ch);
  CERASTES_CHECK(gp->n == 2);  // <- here
  return g - 5;
}
