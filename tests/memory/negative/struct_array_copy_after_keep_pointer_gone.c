// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_pointer.c
// Pins: an element of the source's member is given away whole before `*d = *s` (the source owned, the copy's own destination not counted by question 1919's rule): the least share is nothing and the copy fails
// Pre-registered from record 0081 item 5 before its first run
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

void copy(struct B *d, struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_owns(*s))
    // no `ensures`: after a keeping call on `s`, giving `*d` back beside `owns(*s)` is refused (older than this rule)
{
  keep_slot(&s->a[0]);
  take(&s->a[1]);
  *d = *s; // <- here
}
