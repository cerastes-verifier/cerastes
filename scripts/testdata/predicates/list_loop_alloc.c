// Source of list_loop_alloc.vpr(+.map) in this directory, as the lint fixture of ListLoopTests (record 0071 item 8, Part C: an outer loop whose body declares a node variable, allocates it, sets its members and disposes it with an inner list loop).
// Produced by: cd <a directory with this file> && build/cerastes verify own_list_loop_nested_alloc.c --std=c23 --keep-vpr   (the file without these three header lines; the Part C worktree build frozen in build/m4.5f4/s2/c3/bin (the c3 build; its .vpr is in build/m4.5f4/s2/c3/vpr), tests-to-be draft of the test-mutator; it verifies); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under its original name.)
// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 8 'Loops' (record 0070 item 11 nested): an outer loop whose invariant has no instance (an ordinary-looking integer loop) holds a list loop, so it is a predicate loop at any depth; each iteration allocates a node declared INSIDE the outer body (so not a carrier), sets both members (`next` NULL, which the fold below the node turns into a null instance, question 563) and disposes it with the inner loop; the outer's written measure `k - i` stands, the inner's is implied
// Pre-registered from record 0071 item 8 and 0070 item 11, before any run; verifies in both modes once Part C lands (UNSURE: the outer loop as a predicate loop with no instance in its invariants and nothing carried; the audit's point 'nested loops included')
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_churn(int k)
    CERASTES_REQUIRES(0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->next = NULL;
    n->value = i;
    CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
    while (n != NULL) {
      struct node *next = n->next;
      free(n);
      n = next;
    }
    i++;
  }
}
