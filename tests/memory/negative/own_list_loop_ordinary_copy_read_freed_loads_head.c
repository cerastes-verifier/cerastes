// expect: error lifetime @ L41
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head_alias.c
// Pins: 0073 item 13 (the alias guards): the second twin of the alias positive, the one that REACHES the place: the loop loads `s->head` (so the liveness-only place of the head's block and its alias guards exist) and uses the local copy `n = s->head` taken before it AFTER the list was disposed (`s->head = NULL; nodes_dispose(n)`): the copy's object has ended, so the use of `n` is `lifetime`: one error at that use (the place does not make a dangling copy usable)
// Written from the re-read L-2's probe a1_copy_freed_loop_loads.c (auditor-report-9, issue 1; its verdict: `lifetime` at the use of `n`); the sibling own_list_loop_ordinary_copy_read_freed.c pins the baseline (a loop that does not load the leaf)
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

void copy_read_freed(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
{
  struct node *n = s->head;
  s->head = NULL;
  nodes_dispose(n);
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s->head == NULL) {
      if (n == NULL) {  // <- here
        total++;
      }
    }
    i++;
  }
  (void)total;
  free(s);
}
