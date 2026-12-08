// expect: error permission @ L22
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_loop_two_instances_written.c
// Pins: 0071 'Listed limits' (two empty lists, the pair row's false alarm as for 0070) at a loop's entry: without `a != NULL && b != NULL` the loop's instances may both be null, and the strict row `a != b` fails: `permission` at the invariant clause
// Pre-registered from record 0071 items 8 and 10 and 'Listed limits', before any run; two errors, both `permission`: at the first loop's invariant line (the entry row) and at that loop's closing brace (the back-edge row: the same pair row; FIRST-RUN CORRECTION, question 160: the first draft expected the entry error only, the run added the back edge's at L27)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void lists_dispose_both(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  CERASTES_INVARIANT((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))  // <- here
  CERASTES_DECREASES(a == NULL || cerastes_owns_block(a))
  while (a != NULL) {
    struct node *next = a->next;
    free(a);
    a = next;
  }  // <- here
  CERASTES_INVARIANT(b == NULL || cerastes_owns_block(b))
  while (b != NULL) {
    struct node *next = b->next;
    free(b);
    b = next;
  }
}
