// expect: error permission @ L51
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: LISTED LIMIT (0073 'Not built'): a chain through a holder in a holder, `a->s->head->value`, is not opened
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct outer {
  struct stack *s;
};

int first(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return 0;
  }
  return n->value;
}

int main(void)
{
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) {
    abort();
  }
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  struct outer *a = (struct outer *)malloc(sizeof(struct outer));
  if (a == NULL) {
    abort();
  }
  h->next = NULL;
  h->value = 1;
  s->head = h;
  a->s = s;
  first(h);
  int v = a->s->head->value;  // <- here
  free(a);
  free(s);
  free(h);
  return v;
}
