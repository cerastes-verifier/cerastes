// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16), a global cell written in the loop: the place of `g` is apart by receiver from the members of the parameter `o`, which may be null, only where `o` is not null (a global's place has no null test of its own, so the conjunct is its whole guard)
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B) and S16 il-analyst-b's probe g1, before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int a;
  int b;
};

int g;

void f(struct pair *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns(*o)) && cerastes_owns(g) && 0 <= n && n <= 100)
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)) && cerastes_owns(g))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      o->a = i;
    }
    g = i;
    i++;
  }
}
