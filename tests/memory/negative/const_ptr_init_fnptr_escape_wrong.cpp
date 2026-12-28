// expect: error check @ L31
// mode: c++20
// twin: tests/memory/const_ptr_init_fnptr_escape.cpp
// Pins: record 0078 item 11 (b): an external `const` pointer to a function-pointer table that holds the address of a pointer global gives the pointer's block away: `g` is unknown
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

static const F kf = {&gp, nop};
extern const F *const pf = &kf;

int main()
{
  CERASTES_CHECK(g == 5);  // <- here
  return g - 5 + (pf->q != &gp);
}
