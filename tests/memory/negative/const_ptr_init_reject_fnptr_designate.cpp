// expect: rejected cerastes-unsupported_expression @ L29
// mode: c++20
// twin: tests/memory/const_ptr_init_fnptr_designate.cpp
// Pins: record 0078 item 11 (b): an external function-pointer table makes the pointer global unknown, so a contract's `gp == &ch` is no designation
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

F e = {&gp, nop};

static int f()
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == &ch)  // <- here
{
  return 0;
}

int main()
{
  return f();
}
