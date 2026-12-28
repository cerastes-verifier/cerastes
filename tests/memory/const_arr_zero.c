// expect: verified
// expect: native-ok
// mode: c23
// c-only: a `const` object without an initializer is an error in C++
// Pins: record 0078 item 7: `static const` arrays without an initializer (all zeros, internal linkage): integers, `bool`, structures, rows and pointers
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const int Z[3];
static const bool B[2];
static const struct P S[2];
static const int M[2][2];
static int *const Q[2];

int zi(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[i] + M[i][i] + S[i].x + S[i].y + (B[i] ? 1 : 0);
}

int main(void)
{
  int a = zi(0) + zi(1);
  CERASTES_CHECK(Z[2] == 0 && !B[1] && S[1].y == 0 && M[1][1] == 0 && Q[0] == NULL && Q[1] == NULL);
  return a + (Q[0] == NULL ? 0 : 1);
}
