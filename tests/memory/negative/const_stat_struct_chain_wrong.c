// expect: error check @ L52
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_chain.c
// Pins: after the chain and its loop, `C.b` is claimed to be 4
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct one {
  int a;
};

struct two {
  int a;
  int b;
};

struct three {
  int a;
  int b;
  int c;
};

static const struct one A = {1};
static const struct two B = {2, 3};
const struct three C = {4, 5, 6};

int inner(void)
    CERASTES_ENSURES(r, r == 11)
{
  const int *p = &C.c;
  return B.a + B.b + *p;
}

int outer(void)
    CERASTES_ENSURES(r, r == 16)
{
  const int *q = &C.a;
  return A.a + inner() + *q;
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && s == 16 * i)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    s += outer();
    i++;
  }
  CERASTES_CHECK(s == 32 && C.b == 4);  // <- here
  return s - 32;
}
