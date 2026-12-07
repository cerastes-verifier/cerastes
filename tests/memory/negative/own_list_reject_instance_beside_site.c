// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 item 5: the written list instance stands over a bare pointer parameter with no atom beside it (the closure's instance beside a site is the only one admitted)
// Pre-registered from record 0071 item 5, before any run; one rejection at the clause; UNSURE (the plan's wording "no atom beside it")
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && (n == NULL || cerastes_owns_block(n)))  // <- here
{
  (void)s;
  (void)n;
}
