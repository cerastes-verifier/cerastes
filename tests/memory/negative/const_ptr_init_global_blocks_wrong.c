// expect: error check @ L26
// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global_blocks.c
// Pins: record 0078 item 11 (b): a wrong value read through a pointer global to a `const` scalar, and to a `const` structure
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

static const int N = 5;
static const struct S V = {3, 4};

static const int *gn = &N;
static const struct S *gv = &V;

int of_scalar(void)
    CERASTES_REQUIRES(cerastes_reads(gn) && gn == &N)
    CERASTES_ENSURES(cerastes_reads(gn))
{
  int a = *gn;
  CERASTES_CHECK(a == 6);  // <- here
  return a;
}

int main(void)
{
  int c = gv->y;
  CERASTES_CHECK(c == 3);  // <- here
  return c;
}
