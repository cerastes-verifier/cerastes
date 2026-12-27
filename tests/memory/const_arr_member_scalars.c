// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: array members of a `static const` structure of `bool` and of an enumeration, beside an `int` one reached through a typedef (accepted before Part A): elements read, a range lend of a member
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };
typedef int A2[2];

struct cfg {
  bool on[3];
  enum color c[2];
  A2 lim;
};

static const struct cfg G = {{true, false, true}, {BLUE}, {7, 8}};

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[1])
{
  return p[1];
}

int flag(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == (G.on[i] ? 1 : 0))
{
  return G.on[i] ? 1 : 0;
}

int main(void)
{
  int a = flag(2);
  int b = second(G.lim);
  CERASTES_CHECK(a == 1 && b == 8 && !G.on[1] && G.c[0] == BLUE && G.c[1] == RED);
  CERASTES_CHECK(G.lim[0] == 7);
  return (a - 1) + (b - 8);
}
