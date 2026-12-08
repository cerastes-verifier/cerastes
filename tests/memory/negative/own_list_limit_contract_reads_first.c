// expect: error permission @ L42
// expect: error postcondition @ L47
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 listed limit "a contract or invariant read inside a list it holds" (Audit D SF3, home M8): a CORRECT program that is reported (`first_or` returns `n->value` and says so): the `ensures` reads `n->value` under `n == NULL || cerastes_owns_block(n)`, which gives the list closed, not the first node's cells: `permission` at the `ensures` clause ("the contract of `first_or` reads `n->value` without owning it"), then `postcondition` at the `return` (the read gives nothing to prove `r == n->value` from); one cause, two errors
// Pre-registered from Audit D's probe p/d_contract_reads_first.c (permission at the clause, then postcondition at the return), before any run in the suite; two errors, one cause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int list_first(struct node *n, int otherwise)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n == NULL) {
    return otherwise;
  }
  return n->value;
}

int first_or(struct node *n, int otherwise)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && (n == NULL || r == n->value))  // <- here
{
  if (n == NULL) {
    return otherwise;
  }
  return n->value;  // <- here
}
