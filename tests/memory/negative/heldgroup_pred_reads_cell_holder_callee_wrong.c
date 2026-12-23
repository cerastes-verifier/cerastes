// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/heldgroup_pred_reads_cell_holder_callee.c
// Pins: the same program with a check of a value the cell need not hold: one `check` error
// Pre-registered from record 0075 item 9 (Amended in S16, Commit R-D: conditions (T) and (H)), before any run of the second build: check at the marked line, that error alone
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

char get(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  (void)"abc"[0];
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  char v = get(p);
  CERASTES_CHECK(v == 'z');  // <- here
  return v;
}

int main(void)
{
  return 0;
}
