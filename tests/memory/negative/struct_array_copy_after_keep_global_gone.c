// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_global.c
// Pins: an element of the global's member is given away whole before the copy: the least share is nothing and the copy fails
// Pre-registered from record 0081 item 5 before its first run
#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

static struct B gb;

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

int from_global(void)
    CERASTES_REQUIRES(cerastes_owns(gb))
{
  keep_slot(&gb.a[1]);
  take(&gb.a[2]);
  struct B t = gb; // <- here
  return t.a[0];
}
