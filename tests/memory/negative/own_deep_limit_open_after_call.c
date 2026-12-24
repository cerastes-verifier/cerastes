// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/own_deep_call_gives_back.c
// Pins: 0073 item 17, LISTED LIMIT: after the call that takes the list of `n` and gives it back, the open `m` is inside `n`'s list again, so `m->value` is `permission` at that read (a new load of `n->next` mends it: the positive)
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void touch(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}

int poke_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  m->value = 1;
  touch(n);
  return m->value;  // <- here
}
