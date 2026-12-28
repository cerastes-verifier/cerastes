// expect: error postcondition @ L25
// expect: error postcondition @ L32
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global_designate.c
// Pins: record 0078 item 11 (b): under `gp == &N` and `gv == &V` the values are the blocks' own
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

static int scalar(void)
    CERASTES_REQUIRES(cerastes_reads(gn) && gn == &N)
    CERASTES_ENSURES(r, cerastes_reads(gn) && r == 6)
{
  return *gn;  // <- here
}

static int member(void)
    CERASTES_REQUIRES(cerastes_reads(gv) && gv == &V)
    CERASTES_ENSURES(r, cerastes_reads(gv) && r == 3)
{
  return gv->y;  // <- here
}

int main(void)
{
  return scalar() + member();
}
