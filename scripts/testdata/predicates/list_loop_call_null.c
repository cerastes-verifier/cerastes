// Source of list_loop_call_null.vpr(+.map) in this directory, as a lint fixture of TreeRecursionRealTests (a call `nodes_dispose(NULL)` inside an ordinary loop: the fold on demand over the literal `null` stands in the loop; the base lint refused it too).
// Produced by: cd <a directory with this file's body, named p.c> && build/m4.5f5/s2/b2/bin/cerastes verify p.c --std=c23 --keep-vpr   (the Part B build b2, 2026-12-09; it verifies); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under its original name p.c.)
// expect: verified
// mode: c23
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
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

void spin(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    nodes_dispose(NULL);
    i = i + 1;
  }
}
