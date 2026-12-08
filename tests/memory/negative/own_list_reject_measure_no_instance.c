// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose_written.c
// Pins: 0071 item 10, deviation D2 of session 2 (the orchestrator's answer Q1: a form in neither the items nor the lists): a written list measure over `n` whose loop's invariants hold no instance of it: the measure would name a unit the loop does not carry: `unsupported_annotation` at the clause (home M8)
// Pre-registered from record 0071 item 10 and the Part C reader's Q1, before any run; one rejection: `unsupported_annotation` at the `decreases` clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_count_down(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))  // <- here
  while (i < k) {
    i++;
  }
}
