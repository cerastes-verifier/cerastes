// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_pointer.c
// Pins: PIN (question 1919, record 0081 item 5): the program is CORRECT and needs the least share, but `requires` holds a third atom of the field beside the source and the copy's own destination (`owns(*e)` of the same structure), so the copy takes the first element's share and is refused. Why: with the least there, Silicon answers wrong programs that hold a third atom of the element type 3 to 6 times later or not at all (question 1919); fail closed, M8
// Pre-registered from question 1919 (record 0081 item 5) before its first run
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

void copy(struct B *d, const struct B *s, struct B *e)
    CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_reads(*s) && cerastes_owns(*e))
{
  (void)e;
  keep_slot(&s->a[2]);
  *d = *s; // <- here
}
