// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8): the user writes the block site of `s->head` beside the site of `s` (0055 item 3's merging is not built for a list leaf: the site of `s` already includes its list)
// Pre-registered from record 0071 item 4, before any run; one rejection at the clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && (s->head == NULL || cerastes_owns_block(s->head)))  // <- here
{
  (void)s;
}
