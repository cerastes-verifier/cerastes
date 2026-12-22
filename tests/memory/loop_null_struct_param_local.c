// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16, question 763), the heap place of a pointer local: `b = get()` is apart by receiver from the members of the parameter `o`, which may be null, only where `o` is not null; its cell is carried by the loop, so the invariant's claim about `*b` holds and the check after the loop proves (S11 Audit A, N6)
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B) and S11 Audit A, N6 (probe k04), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

int *get(void)
    CERASTES_ENSURES(q, q != NULL && cerastes_owns(*q));

void f(struct pair *o, int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && (o == NULL || cerastes_owns(*o)))
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)))
{
  int *b = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *b == i - 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *b = i;
    if (o != NULL) {
      o->b = i;
    }
    i++;
  }
  CERASTES_CHECK(*b == n - 1);
}

void heap_unit(void)
{
  int *t = (int *)malloc(sizeof(int));
  free(t);
}
