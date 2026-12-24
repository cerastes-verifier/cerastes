// expect: error uninitialized @ L37
// mode: c23, c++20
// twin: tests/memory/own_list_create_chain_open.c
// Pins: 0073 item 17 at a constructor's return: the second of the two new nodes has no value: the nested fold of `m` below `n` reports the value row of the nested level
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `uninitialized` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_two(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = m;
  n->value = 1;
  s->head = n;
  return s;  // <- here
}
