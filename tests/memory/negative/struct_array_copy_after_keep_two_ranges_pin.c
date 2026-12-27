// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep.c
// Pins: PIN, fail closed, home M8 (questions 1917 and 1919, record 0081 items 3 and 5; the second atom here is a READ one): the program is CORRECT and needs the least share (the keep leaves slot 1 a smaller share than slot 0), but its function holds two read ranges of one field (`reads(*s)` and `reads(*q)` of the same structure type), which may be one block, so the copy takes the first element's share and is refused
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

int first(const struct B *s, const struct B *q)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*q))
{
  (void)q;
  keep_slot(&s->a[1]);
  struct B t = *s; // <- here
  return t.a[0];
}
