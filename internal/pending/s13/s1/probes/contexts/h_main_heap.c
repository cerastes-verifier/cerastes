#include "common.h"

int count;

int main(void)
{
  struct stack *s = malloc(sizeof *s);
  if (s == NULL) {
    return 0;
  }
  s->head = malloc(sizeof *s->head);
  if (s->head == NULL) {
    free(s);
    return 0;
  }
  s->head->next = NULL;
  s->head->value = 1;
  count = s->head->value;
  free(s->head);
  free(s);
  return 0;
}
