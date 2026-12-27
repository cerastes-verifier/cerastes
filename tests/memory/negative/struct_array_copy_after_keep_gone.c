// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep.c
// Pins: an element of the array member is given away whole before the copy: the least share is nothing and the copy fails
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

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

int first(struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  keep_slot(&s->a[1]);
  take(&s->a[2]);
  struct B t = *s; // <- here
  return t.a[0];
}
