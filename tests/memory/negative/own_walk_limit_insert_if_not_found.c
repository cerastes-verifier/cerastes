// expect: error permission @ L44
// mode: c23, c++20
// twin: tests/memory/own_walk_found_then_insert.c
// Pins: 0077 item 8 (listed limit): `if (p == NULL) stack_push(s, k);` after a search: the `if` mentions the cursor, so the list is still lent in its body and cannot be handed over
// Pre-registered from record 0077 (S14), before any run on a build with kept walks
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = s->head;
  m->value = k;
  s->head = m;
}

void stack_add_missing(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *p = s->head;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    if (p->value == k) {
      break;
    }
    p = p->next;
  }
  if (p == NULL) {
    stack_push(s, k);  // <- here
  }
}
