// expect: rejected cerastes-unsupported_statement @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose_written.c
// Pins: 0071 item 10 and 0070 item 10's M8 (the orchestrator's answer Q2): the written list measure on a `do ... while`: the spelling is read, then `predicate_loop_ok` refuses every `do ... while` that holds an instance: `unsupported_statement` at the `do`
// Pre-registered from record 0071 item 10 and the Part C reader's Q2, before any run; one rejection: `unsupported_statement` at the `do` line (no new refusal text)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose_do(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  do {  // <- here
    struct node *next = n->next;
    free(n);
    n = next;
  } while (n != NULL);
}
