// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_decl.c
// Pins: record 0071 item 6: a node variable whose address is taken gets no inserted `unfold` (the reader inserts only for an unmarked pointer variable whose address is not taken; home M8): `struct node **pp = &n;` then `n->value` is the ordinary `permission` error at the read
// Pre-registered from record 0071 item 6 (the orchestrator's pin of a shape the record excludes without naming), before any run; one error: `permission` at the read; UNSURE: the program may be refused earlier (an address-taken pointer to a list node in a program with a list predicate) or the read may report another category, in which case the pin records what the reader does
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_addr_taken(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node **pp = &n;
  if (pp == NULL) {
    abort();
  }
  int v = n->value;  // <- here
  return v;
}
