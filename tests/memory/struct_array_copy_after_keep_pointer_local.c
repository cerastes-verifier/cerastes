// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 5, `*d = *s` where the source is the one atom of `requires` (question 1919), the destination a local or a heap object: after a callee kept part of one element's share of the source, the copy takes the least share over the member
// Pre-registered from question 1919 (record 0081 item 5) before its first run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct B {
  int a[4];
  int n;
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int to_local(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  struct B t = {{0, 0, 0, 0}, 0};
  struct B *d = &t;
  keep_slot(&s->a[2]);
  *d = *s;
  CERASTES_CHECK(d->a[2] == s->a[2] && d->a[0] == s->a[0] && d->n == s->n);
  return t.n;
}

void to_heap(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  struct B *d = (struct B *)malloc(sizeof(struct B));
  if (d == NULL)
  {
    return;
  }
  keep_slot(&s->a[2]);
  *d = *s;
  CERASTES_CHECK(d->a[2] == s->a[2] && d->a[0] == s->a[0] && d->n == s->n);
  free(d);
}
