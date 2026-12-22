// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/heap_loop_null_root_receiver_nonnull.c
// Pins: 0065 item 19d (S16): `x` really is the member's address and `p` is not null: the receiver conjunct is the old one there, so the cell is held once (by the place of `p`), the alias ends with the block, and a write through it after `free(p)` is reported
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

void f(void)
{
  struct pair *p = (struct pair *)calloc(1, sizeof(struct pair));
  if (p == NULL) {
    return;
  }
  int *x = &p->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->a = i;
    *x = i;
    i += 1;
  }
  free(p);
  *x = 0;  // <- here
}
