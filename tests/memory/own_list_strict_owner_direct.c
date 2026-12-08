// expect: verified
// expect: native-ok
// mode: c23, c++20
// verify-options: --strict-owner
// Pins: record 0071 "Not built" (`--strict-owner` on a program with such a list; Audit D SF1): a list program that `--strict-owner` accepts: `malloc` straight into the owning member `s->head` (p4: the result goes to an owner) and `free(n)` of a parameter whose contract takes its block (p6); its must-fail twin is negative/own_list_strict_owner_direct_leak.c (one `free` dropped: `leak`), and negative/own_list_strict_owner.c pins the consumer, refused
// Pre-registered from Audit D's probe p/h_strict_owner_push.c (verified), before any run in the suite; verifies in both modes under `--strict-owner`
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
  free(n);
}
