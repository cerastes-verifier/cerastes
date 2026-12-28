// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (b): a pointer global that was moved away (`gp != K` in the callee's code and its `ensures`) and then assigned a local that holds K designates K again
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: `gp = q` of a local that holds K, and `gp != K` after a move to `M`
// Corrected after the first run of the built code: `gp != K` in `main` after the call compares a pointer of unknown target (`lifetime`, `pointer-comparison`, right); the check stands where `gp` is known
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int M[3] = {7, 8, 9};
static const int *gp = K;

static void move(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(cerastes_owns(gp) && gp != K)
{
  gp = M;
  CERASTES_CHECK(gp != K);
}

static int back(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(r, cerastes_owns(gp) && gp == K && r == 2)
{
  const int *q = K;
  gp = q;
  CERASTES_CHECK(gp == K);
  return gp[1];
}

int main(void)
{
  move();
  int a = back();
  int b = gp[1];
  CERASTES_CHECK(a == 2 && b == 2);
  return a + b - 4;
}
