// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L38
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose_written.c
// Pins: 0071 item 10 and 'Not built' (home M8): a list measure beside another component of one `decreases` (the list first, and the integer first): the list is alone or it is not a measure: `unsupported_annotation` at the clause
// Pre-registered from record 0071 item 10, before any run; two rejections: `unsupported_annotation` at each `decreases` clause (the reader's 'a list measure beside another component: M8')
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void dispose_upto(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= k)
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n), k - i)  // <- here
  while (n != NULL && i < k) {
    struct node *next = n->next;
    free(n);
    n = next;
    i++;
  }
}

void dispose_upto_int_first(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i, n == NULL || cerastes_owns_block(n))  // <- here
  while (n != NULL && i < k) {
    struct node *next = n->next;
    free(n);
    n = next;
    i++;
  }
}
