// expect: rejected cerastes-unsupported_annotation @ L22
// expect: rejected cerastes-unsupported_annotation @ L32
// expect: rejected cerastes-unsupported_annotation @ L37
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 3 (home M8): `owning` on a local pointer to a list node, on a parameter pointing to a structure that holds a list, and on a function whose result does
// Pre-registered from record 0071 item 3, before any run; three rejections, each at the attribute's declaration (the local's line, the parameter's function head, the function's head); UNSURE: the lines of the last two
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int owning_local(void)
{
  CERASTES_OWNING struct node *n = (struct node *)malloc(sizeof(struct node));  // <- here
  if (n == NULL) {
    return 1;
  }
  n->next = NULL;
  n->value = 0;
  free(n);
  return 0;
}

void owning_param(CERASTES_OWNING struct stack *s)  // <- here
{
  free(s);
}

CERASTES_OWNING struct stack *owning_result(void)  // <- here
{
  abort();
}
