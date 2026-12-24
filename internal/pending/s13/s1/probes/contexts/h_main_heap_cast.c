#include "common.h"

int main(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    return 0;
  }
  s->head = (struct node *)malloc(sizeof(struct node));
  if (s->head == NULL) {
    free(s);
    return 0;
  }
  s->head->next = NULL;
  s->head->value = 1;
  int v = s->head->value;
  free(s->head);
  free(s);
  return v == 1 ? 0 : 1;
}
