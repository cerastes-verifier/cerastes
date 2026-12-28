// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (b): `gp == &N` and `gv == &V`, a scalar's and a structure's block designated in a contract
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: `&N` in the designation position of a contract (the record's `p == K` of a scalar)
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
    CERASTES_ENSURES(r, cerastes_reads(gn) && r == 5)
{
  return *gn;
}

static int member(void)
    CERASTES_REQUIRES(cerastes_reads(gv) && gv == &V)
    CERASTES_ENSURES(r, cerastes_reads(gv) && r == 4)
{
  return gv->y;
}

int main(void)
{
  int a = scalar();
  int b = member();
  CERASTES_CHECK(gn == &N && gv == &V);
  return a + b - 9;
}
