// expect: error termination @ L31
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_dispose.c
// Pins: 0073 "Listed limits" (not rejected; fail closed; the nested fact is per snapshot; a listed limit: M8): a LOOP over a node list inside a function of a recursion cycle that calls into the cycle: the iterative `items_dispose` (a predicate loop over `i`) calls `folder_dispose(i->sub)`, and `folder_dispose` calls `items_dispose`: the loop's snapshot gives the call no nested fact over the loop's own `i`, so Silicon's termination check reports `termination` at the call ("the recursion through this call to `folder_dispose` may not terminate: the nodes `f` owns may not get fewer") although the program is correct; own_nodes_folder_dispose.c, whose `items_dispose` recurses, verifies
// Pre-registered from Audit C (build/m4.5f5/s3/auditor-report-3.md, issue 6; probe q4_loop.c in /tmp/claude-1000/s/204128943183/scratchpad/audit-c/) (c3's output: one `termination` at the call, a note at the measure of `folder_dispose`), before any run in the suite; one error, a listed limit pinned as it behaves
#include <cerastes.h>
#include <stdlib.h>

struct item;

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  int size;
};

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f));

void items_dispose(struct item *i)
    CERASTES_REQUIRES(i == NULL || cerastes_owns_block(i))
{
  CERASTES_INVARIANT(i == NULL || cerastes_owns_block(i))
  while (i != NULL) {
    struct item *n = i->next;
    folder_dispose(i->sub);  // <- here
    free(i);
    i = n;
  }
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f))
{
  if (f != NULL) {
    items_dispose(f->items);
    free(f);
  }
}
