// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_loop_alias_site_consumed.c
// Pins: the il-analyst's soundness note (il-analyst-c report 1, section 7): the same alias (`n = m`) but the `ensures` hands the site over `m` back: the fold on demand consumed it at the loop's entry and the loop freed the node, so the function cannot hand `m` back: `permission` at the function's end (the `ensures` site's cells are not held), NEVER verified (a verified outcome would be a double count of the site's cells: unsound)
// Pre-registered from the il-analyst-c report 1 section 7, before any run; one error: `permission` at the closing brace, as own_list_push_node_freed.c (UNSURE: the category (`permission` there, `postcondition` possible) and the number of errors at the brace)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_dispose_all(struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(m))
    CERASTES_ENSURES(cerastes_owns_block(m))
{
  struct node *n = m;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}  // <- here
