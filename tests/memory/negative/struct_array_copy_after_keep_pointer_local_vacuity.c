// expect: error check @ L31
// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_pointer_local.c
// Pins: a false check after `*d = *s` into a local and into a heap object: no least statement cuts its path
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
  CERASTES_CHECK(d->n == 0); // <- here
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
  CERASTES_CHECK(d->n == 0); // <- here
  free(d);
}
