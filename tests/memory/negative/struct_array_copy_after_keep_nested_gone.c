// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_nested.c
// Pins: an element of the nested member is given away whole before the copy: the least share is nothing and the copy fails
// Pre-registered from record 0081 item 5 before its first run
#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

struct O {
  struct B in;
  int k;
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

int nested(struct O *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  keep_slot(&s->in.a[3]);
  take(&s->in.a[1]);
  struct O t = *s; // <- here
  return t.in.a[0];
}
