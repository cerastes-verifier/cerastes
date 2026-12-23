// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16): two roots that may be null: the place of `x` is apart from each one's members only where that one is not null, and the places of `r`'s members are apart from `o`'s only where `o` is not null
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int a;
  int b;
};

void f(struct pair *o, struct pair *r, int *x, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns(*o)) && (r == NULL || cerastes_owns(*r)))
    CERASTES_REQUIRES(cerastes_owns(*x) && 0 <= n && n <= 100)
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)) && (r == NULL || cerastes_owns(*r)))
    CERASTES_ENSURES(cerastes_owns(*x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *x = i;
    if (o != NULL) {
      o->a = i;
    }
    if (r != NULL) {
      r->b = i;
    }
    i++;
  }
}
