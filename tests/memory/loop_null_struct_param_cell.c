// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16, question 763), in a unit without a heap call: the place of the parameter `x` is apart by receiver from the members of the EARLIER parameter `o` only where `o` is not null; `o` may be null by its `requires`, and the loop writes `*x` and, under the test, `o->a`
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B) and S11 Audit A, N6, before any run
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int a;
  int b;
};

void f(struct pair *o, int *x, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns(*o)) && cerastes_owns(*x) && 0 <= n && n <= 100)
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)) && cerastes_owns(*x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      o->a = i;
    }
    *x = i;
    i++;
  }
}
