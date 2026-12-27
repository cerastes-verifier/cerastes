// expect: error permission @ L39
// expect: error permission @ L53
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_pointer_local.c
// Pins: an element of the source's member is given away whole before `*d = *s` into a local and into a heap object: the least share is nothing and each copy fails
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

// takes its cell whole and gives back the liveness cell only
void take(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int to_local(struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  struct B t = {{0, 0, 0, 0}, 0};
  struct B *d = &t;
  keep_slot(&s->a[2]);
  take(&s->a[1]);
  *d = *s; // <- here
  return t.n;
}

void to_heap(struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  struct B *d = (struct B *)malloc(sizeof(struct B));
  if (d == NULL)
  {
    return;
  }
  keep_slot(&s->a[2]);
  take(&s->a[1]);
  *d = *s; // <- here
  free(d);
}
