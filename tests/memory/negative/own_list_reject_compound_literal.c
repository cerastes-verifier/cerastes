// expect: rejected cerastes-unsupported_expression @ L20
// c-only: a compound literal of a structure is not C++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 3 (home M8): a compound literal of a structure that holds a list
// Pre-registered from record 0071 item 3, before any run; one rejection at the literal; UNSURE: the tag (`unsupported_expression`)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int use_literal(void)
{
  struct stack *p = &(struct stack){ NULL };  // <- here
  return p->head == NULL;
}
