// expect: error lifetime @ L40
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head_alias.c
// Pins: the BASELINE (Commit 2's behaviour, the same Viper before Part L; reworded after the re-read L-2, issue 1): a local copy `n = s->head` used in a loop after the list it points to was disposed (`s->head = NULL; nodes_dispose(n)`) is `lifetime` at that use: one error. This loop does NOT load `s->head`, so it never reaches item 13's place; the twin that does (the loop loads `s->head` too, so the place and its alias guards exist) is own_list_loop_ordinary_copy_read_freed_loads_head.c. Twin of the alias positive for the dangling-copy rule only
// Written from the auditor's probe p13_copy_read_freed.c (auditor-report-7; settled 2026-12-09 with the advisor, logged in questions.md; its verdict: `lifetime` at the use of the copy). It replaces the withdrawn own_list_loop_ordinary_local_copy.c, whose claim (a local copy used in a loop that does not load the leaf stays `lifetime`) is false for the tool: that form verifies, on Commit 2's binary too, because the loop frames the copy as an ordinary heap place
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
    if (n == NULL) {  // <- here
      total++;
    }
    i++;
  }
  (void)total;
  free(s);
}
