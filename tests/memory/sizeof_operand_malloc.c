// expect: verified
// expect: native-ok
// c-only: the conversion from `void*` without a cast is C
// Pins: record 0084 C7, question 2026: the everyday `malloc` operands stay accepted: `sizeof *p`, `sizeof(int)` times a count (the count times `sizeof *p` is refused for itself, decision 0065 item 1) and `sizeof(((struct node*)0)->value)`. The twin: negative/sizeof_operand_malloc_wrong.c
#include <stdlib.h>
#include <cerastes.h>

struct node { int value; struct node* next; };

int of_an_array(void)
    CERASTES_ENSURES(r, r == 7)
{
  int n = 4;
  int* p = malloc((size_t)n * sizeof(int));
  if (p == NULL) {
    return 7;
  }
  p[3] = 7;
  int got = p[3];
  free(p);
  return got;
}

int of_a_structure(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct node* p = malloc(sizeof *p);
  if (p == NULL) {
    return 5;
  }
  p->value = 5;
  p->next = NULL;
  int got = p->value;
  free(p);
  return got;
}

int of_a_member_type(void)
    CERASTES_ENSURES(r, r == 3)
{
  int* p = malloc(sizeof(((struct node*)0)->value));
  if (p == NULL) {
    return 3;
  }
  *p = 3;
  int got = *p;
  free(p);
  return got;
}
