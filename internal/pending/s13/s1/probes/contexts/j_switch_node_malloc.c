#include "common.h"

int main(void)
{
  struct node *n = malloc(sizeof *n);
  if (n == NULL) {
    return 0;
  }
  n->next = NULL;
  n->value = 1;
  switch (n->value) {
  case 1:
    break;
  default:
    break;
  }
  free(n);
  return 0;
}
