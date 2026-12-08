// expect: error permission @ L51
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: (the program is CORRECT and is reported: nothing in it can fail but the unopened read) 0071 listed limit (pin, home M8; DECISION O2; Audit D N4): a dereference through a global node pointer, `g->value` after `g = a`, gets no inserted `unfold` and fails closed with the ordinary `permission` error at the read (the list stays owned by `a`, which `nodes_dispose(a)` then frees)
// Pre-registered from record 0071 item 6 and its listed limits and Audit D's probe p/d_global_deref.c (permission), before any run in the suite; one error: `permission` at the read
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int list_first(struct node *n, int otherwise)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return otherwise;
  }
  return n->value;
}

struct node *g;

int main(void)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  if (a == NULL) {
    abort();
  }
  a->next = NULL;
  a->value = 1;
  list_first(a, 0);
  g = a;
  int v = g->value;  // <- here
  nodes_dispose(a);
  if (v != 1) {
    abort();
  }
  return 0;
}
