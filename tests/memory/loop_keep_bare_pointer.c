// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 4: a place with a bare pointer receiver (`*q`) is reached by every store of its field: a global or a member the pointer may point at (`q == &gs.x`, `q == &p->x`); the loop states what it holds
#include <cerastes.h>
#include <stddef.h>

struct G {
  int x;
  int y;
};

struct G gs;

void global_member(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && *q == 7)
    CERASTES_ENSURES(cerastes_owns(*q))
{
  if (q == &gs.x) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && (i == 0 ? *q == 7 : *q == i - 1))
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      gs.x = i;
      i = i + 1;
    }
    CERASTES_CHECK(*q == 2);
  }
}

void param_member(struct G *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_owns(*q) && *q == 7)
    CERASTES_ENSURES(cerastes_owns(*q))
{
  if (q == &p->x) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && (i == 0 ? *q == 7 : *q == i - 1))
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      p->x = i;
      i = i + 1;
    }
    CERASTES_CHECK(*q == 2);
  }
}
