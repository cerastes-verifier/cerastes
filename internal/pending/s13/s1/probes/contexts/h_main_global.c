#include "common.h"

static struct stack gs;
static struct node gn;

int main(void)
{
  struct stack *p = &gs;
  gn.value = 2;
  gn.next = NULL;
  p->head = &gn;
  int v = p->head->value;
  return v == 2 ? 0 : 1;
}
