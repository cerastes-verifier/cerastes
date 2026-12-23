// expect: error permission @ L41
// mode: c23, c++20
// twin: tests/memory/heldgroup_pred_reads_cell_int_ro.c
// Pins: C1: the callee keeps the read share: one `permission` error at the return, the group's give-back row (the own amount would end in the internal check, exit 3); a `static const int` array read with a variable index
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: permission at the marked line, that error alone, no internal check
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

static const int K[2] = {1, 2};

void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

int f(const int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  (void)K[i];
  keepr(p);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
