// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 11 (b): a pointer global whose own address a `static` function-pointer table holds is still known: `gp == &ch` and a member through `gp`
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
  CERASTES_CHECK(gp->n == 1);
  return g - 5;
}
