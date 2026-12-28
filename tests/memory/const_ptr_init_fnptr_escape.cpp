// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 11 (b): a `static` pointer to a block of a `static const` structure, held by a function-pointer table that no other file can reach: `g` keeps its value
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
static const F *const pf = &kf;

int main()
{
  CERASTES_CHECK(g == 5);
  return g - 5 + (pf->q != &gp);
}
