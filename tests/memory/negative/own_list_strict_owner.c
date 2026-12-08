// expect: rejected cerastes-owner_result_unowned @ L28
// expect: rejected cerastes-owner_result_unowned @ L40
// expect: rejected cerastes-owner_release_unowned @ L56
// expect: rejected cerastes-owner_release_unowned @ L67
// expect: rejected cerastes-owner_release_unowned @ L80
// expect: rejected cerastes-owner_result_unowned @ L88
// expect: rejected cerastes-owner_release_unowned @ L92
// mode: c23, c++20
// verify-options: --strict-owner
// twin: tests/memory/own_list_stack.c
// Pins: record 0071 "Not built" (`--strict-owner` on a program with such a list; Audit D SF1, one pin of what the rules as built say): the consumer (own_list_stack.c) under `--strict-owner` is refused: a `malloc` result kept in a local (`owner_result_unowned`, 0058 item 3's p4), the result of `create_stack` kept in a local, and a `free` of a non-owning local or of a parameter that is not an owner by name (`owner_release_unowned`, p6); the default mode verifies the same program
// Pre-registered from Audit D's probe p/c2_strict_owner_stack.c (7 rejections), before any run in the suite; seven rejections, one per call, each at its line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));  // <- here
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));  // <- here
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *head = s->head;
  int result = head->value;
  s->head = head->next;
  free(head);  // <- here
  return result;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL)
  {
    struct node *next = n->next;
    free(n);  // <- here
    n = next;
  }
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL)
  {
    struct node *next = n->next;
    free(n);  // <- here
    n = next;
  }
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();  // <- here
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_dispose(s);  // <- here
  return 0;
}
