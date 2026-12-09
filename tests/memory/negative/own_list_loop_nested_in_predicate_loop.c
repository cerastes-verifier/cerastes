// expect: rejected cerastes-unsupported_statement @ L37
// mode: c23, c++20
// twin: tests/memory/own_list_loop_nested_loads_head.c
// Pins: 0073 item 13 (last sentence; "Not built": D6 for a loop nested inside a predicate loop, home M8) and record 0071 item 11: the OUTER loop is a PREDICATE loop (its invariant holds the instance over the local list `n`) and its body, through an inner ordinary loop, loads `s->head` of the `requires` block site: the predicate loop uses the pointer variable `s`, which is not the argument of an instance of its invariants, at any depth, so the reader refuses the loop at its keyword (`unsupported_statement`, as own_list_reject_loop_predicate_reads_site_leaf.c and own_list_reject_loop_uses_site.c); the nested loop never gets a place. EVIDENCE for the form: the il-analyst's report that check_program refuses `s` in a predicate loop at any depth. An earlier registration expected `lifetime` at the inner load with the instance over `n` as a parameter beside the site in one contract, which record 0069 item 4 refuses at the `requires`
// Pre-registered from record 0073 item 13 as amended for item 3 and the il-analyst's check_program finding, before any run; one rejection at the outer loop keyword (UNSURE: the line is the outer `while`'s)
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

int build_nested(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  struct node *n = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && (n == NULL || cerastes_owns_block(n)))
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < k)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (s->head == NULL) {
        j++;
      } else {
        j++;
      }
    }
    m->next = n;
    m->value = j;
    n = m;
    i++;
  }
  nodes_dispose(n);
  return i;
}
