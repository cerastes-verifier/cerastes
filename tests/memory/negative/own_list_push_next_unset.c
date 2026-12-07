// expect: error uninitialized @ L30
// expect: error permission @ L30
// expect: error leak @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 8: the node's `next` is never written: the link's flag row fails (`uninitialized`), the nested list's held row fails (`permission`, "returns without holding the list `s->head->next` owns") and the list is not handed back (`leak`), all three at the closing brace
// Pre-registered from record 0071 item 8, before any run; one error: `uninitialized` at the closing brace ("… while `n->next` has no value") First-run correction (question 160): the build reports `uninitialized` (as registered; it matched in the first run, which prints only extra errors) AND `permission` (item 8's nested held row) and `leak`, all at the closing brace (L30 after the added header lines); an earlier report 6 misread the run as a replacement.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = value;
  s->head = n;
}  // <- here
