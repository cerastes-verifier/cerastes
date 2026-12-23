// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16): the same with a `char` member: the place of the parameter `x` of type `char *` is apart by receiver from the `char` member of the EARLIER parameter `o`, which may be null, only where `o` is not null
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  char c;
  int n;
};

void f(struct rec *o, char *x, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns(*o)) && cerastes_owns(*x) && 0 <= n && n <= 100)
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)) && cerastes_owns(*x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      o->c = 'a';
    }
    *x = 'b';
    i++;
  }
}
