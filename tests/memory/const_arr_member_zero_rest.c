// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: the zero-filled elements of an array of structures that is a member of a `static const` structure, read in `main` and claimed by a holder's contract
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct A {
  struct P e[3];
  int n;
};

static const struct A G = {{{1, 2}}, 7};

int last(void)
    CERASTES_ENSURES(r, r == 0 && G.e[1].x == 0 && G.e[2].y == 0)
{
  return G.e[2].x;
}

int main(void)
{
  CERASTES_CHECK(G.e[1].x == 0 && G.e[1].y == 0 && G.e[2].x == 0 && G.e[2].y == 0);
  CERASTES_CHECK(G.e[0].x == 1 && G.e[0].y == 2 && G.n == 7);
  return last();
}
