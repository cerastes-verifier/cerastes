// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_part_beside_part.c
// Pins: 0065 item 19b, the third site of table T-B (the pairwise guard of two heap array places): two roots that are one block (`t = s`), both non-null. The outcome is the same before and after 19b: the site is pinned by text, no program observes its null test: the write through `t` is a write to `s`'s array, so the check of the value from before the loop is not provable
// Pre-registered from S11 session 1's audit B probe w4.c (w4a), before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf { int a[4]; };

void f(void)
{
  struct buf *s = (struct buf *)calloc(1, sizeof(struct buf));
  if (s == NULL) {
    return;
  }
  struct buf *t = s;
  s->a[1] = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s->a[0] = i;
    t->a[1] = i + 10;
    i += 1;
  }
  CERASTES_CHECK(s->a[1] == 5);  // <- here
  free(s);
}
