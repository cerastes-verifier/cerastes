// Source of list_loop_handover.vpr(+.map) in this directory, as the lint fixture of ListLoopTests (record 0071 item 8 "Loops", audit CL B1: a loop whose only list statement is a call whose contract holds a list instance, over a node variable its body declares).
// Produced by: cd <a directory with this file> && build/cerastes verify c1_consume_null.c --std=c23 --keep-vpr   (the file without these three header lines, named c1_consume_null.c; the worktree build of M4.5f4 session 2 Part C, 2026-12-08; it verifies); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under its original name c1_consume_null.c.)
// expect: verified
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void consume(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void f(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct node *m = NULL;
    consume(m);
    i++;
  }
}
