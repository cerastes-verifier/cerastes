// expect: rejected cerastes-unsupported_annotation @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4: 0069 item 4's "every atom is an instance" is amended for the list instance only: a user's predicate instance beside the block site of a stack stays `unsupported_annotation`
// Pre-registered from record 0071 item 4, before any run; one rejection at the instance
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void touch(struct stack *s, struct cell *c)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cell(c))  // <- here
{
  (void)s;
  (void)c;
}
