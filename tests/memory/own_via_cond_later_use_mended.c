// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19, the ways out of its listed limit on a later use of the node behind a read under a flag, in a function with a written step: the use
// stands under an `if` with the same condition, with the read inside that `if` or in front of it, for a comparison and for a call whose contract reads it
// Written after Audit U; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int head_value(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && s->head != NULL && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  return s->head->value;
}

int compare_under_the_same_if(struct node *o, struct node *n, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  int v = 0;
  if (have) {
    v = n->next->value > 0;
    v = n->next == n;
  }
  return v;
}

int compare_alone_under_an_if(struct node *o, struct node *n, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  int v = have && n->next->value > 0;
  if (have) {
    v = n->next == n;
  }
  return v;
}

int call_under_the_same_if(struct stack *s, int have)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head == NULL) {
    return 0;
  }
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = NULL;
  x->value = 1;
  CERASTES_FOLD(cerastes_owns_block(x));
  CERASTES_UNFOLD(cerastes_owns_block(x));
  free(x);
  int v = 0;
  if (have) {
    v = s->head->value > 0;
    v = head_value(s);
  }
  return v;
}

int call_alone_under_an_if(struct stack *s, int have)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head == NULL) {
    return 0;
  }
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = NULL;
  x->value = 1;
  CERASTES_FOLD(cerastes_owns_block(x));
  CERASTES_UNFOLD(cerastes_owns_block(x));
  free(x);
  int v = have && s->head->value > 0;
  if (have) {
    v = head_value(s);
  }
  return v;
}
