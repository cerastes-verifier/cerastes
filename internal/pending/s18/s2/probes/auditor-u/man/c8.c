#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};

int one(struct stack *s, int have)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  int v = have && s->head != NULL && s->head->value > 0;
  v = have && s->head != NULL && s->head->next != NULL && s->head->next->value > 0;
  switch (v) {
  case 1: {
    v = have ? (s->head != NULL ? s->head->value : 1) : 2;
  } break;
  default:;
  }
  return s && s->head && s->head->value;
}
void st(struct stack *s, int have)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  s->size = have && s->head != NULL && s->head->value > 0;
  if (s->head != NULL) {
    s->head->value = have ? s->head->value : 2;
    have ? s->head->value = 3 : 0;
    have && (s->head->value = 3);
  }
  int a[2] = {have && s->head != NULL && s->head->value > 0, 3};
  s->size = a[0];
  a[have && s->head != NULL && s->head->value > 0] = 3;
}
