// expect: error leak @ L34
// mode: c23, c++20
// verify-options: --strict-owner
// twin: tests/memory/own_list_strict_owner_direct.c
// Pins: record 0071 "Not built" (`--strict-owner` on a program with such a list; Audit D SF1): the verified twin with the `free(n)` of `node_free_last` dropped: the function takes the block of `n` and the list `n->next` owns (null here) and neither frees nor hands it back: `leak` at the closing brace (`--strict-owner` adds no error: the rejections of p4 and p6 are about where a result goes and what a free releases)
// Pre-registered from the verified twin own_list_strict_owner_direct.c (Audit D's probe p/h_strict_owner_push.c), before any run in the suite; one error: `leak` at the closing brace of `node_free_last`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push_first(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  s->head = (struct node *)malloc(sizeof(struct node));
  if (s->head == NULL) {
    abort();
  }
  s->head->next = NULL;
  s->head->value = value;
}

void node_free_last(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n) && n->next == NULL)
{
}  // <- here
