// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16, question 763) with 19a's cell place as the asking place: `r` is a pointer local that holds a block given back by a function without a body, in a unit with a counted `int` allocation (elsewhere, so 19a is on and `f` has no array of its own); its value place is apart by receiver from the members of `o` only where `o` is not null, and `o` may be null at the loop's entry
// Pre-registered from record 0065 items 19a and 19d (S16 session 1, after Commit 2; the advisor's "Commit 2" point 2), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

int *get(void)
    CERASTES_ENSURES(q, q != NULL && cerastes_owns(*q));

int f(int c, int n)
    CERASTES_REQUIRES(0 <= c && c <= 1 && 2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct pair *o = NULL;
  if (c == 1) {
    o = (struct pair *)calloc(1, sizeof(struct pair));
  }
  int *r = get();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(i == 0 || *r == i - 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = i;
    if (o != NULL) {
      o->a = i;
    }
    i++;
  }
  CERASTES_CHECK(*r == n - 1);
  free(o);
  return 0;
}

// the unit has a counted int allocation that `f` does not use
void unrelated(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *q = (int *)malloc(n * sizeof(int));
  free(q);
}
