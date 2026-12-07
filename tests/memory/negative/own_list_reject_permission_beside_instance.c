// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 item 4: a permission atom beside the written list instance (0070 item 4 as built: no atom beside an instance)
// Pre-registered from record 0071 item 4, before any run; one rejection at the clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch(struct node *n, int *p)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(*p))  // <- here
{
  (void)n;
  (void)p;
}
