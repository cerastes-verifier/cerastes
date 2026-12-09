// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_dispose.c
// Pins: 0073 item 10 and S59 (r)'s unheld twin, across two predicates: a recursive call on a parameter `q` whose list the function does not hold, with `q != NULL && q != i` (so the call neither skips the fold on demand nor recurses on `i` itself): the fold on demand's row alone, one `permission` at the call
// Pre-registered from record 0073 items 10, before any run; one error (UNSURE: a `lifetime` beside the `permission`, as own_tree_rec_dispose_unheld.c's) Reshaped after the first run (a test-writing error, approved by the orchestrator): the first version wrapped the call in `if (q != NULL)`, added only to silence the ordinary compilers' infinite-recursion warning; comparing the unheld `q` is itself a use of an unheld pointer, so the run reported a `lifetime` at the `if` (L47) beside the `permission` at the call. The `if` is dropped (negatives are exempt from native-ok); the one error is the same `permission` at the same call, whose line moved from L48 to L47 with the removed line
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
  if (i != NULL) {
    folder_dispose(i->sub);
    items_dispose(i->next);
    free(i);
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

void items_unheld(struct item *i, struct item *q)
    CERASTES_REQUIRES((i == NULL || cerastes_owns_block(i)) && q != NULL && q != i)
{
  items_unheld(q, q);  // <- here
  items_dispose(i);
}
