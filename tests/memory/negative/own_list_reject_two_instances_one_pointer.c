// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 item 4 and 0069 item 4: the same pointer is the argument of two list instances in one clause list
// Pre-registered from record 0071 item 4, before any run; one rejection at the second instance's clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && (n == NULL || cerastes_owns_block(n)))  // <- here
{
  (void)n;
}
