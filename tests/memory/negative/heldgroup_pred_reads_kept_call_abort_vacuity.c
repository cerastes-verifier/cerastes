// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/heldgroup_pred_reads_kept_call_abort.c
// Pins: vacuity: a CERASTES_CHECK(false) after the lend and the call, before `abort()`, fails, so that point is reachable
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

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

void other(void)
{
  (void)"xyz"[0];
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  (void)"abc"[0];
  keepr(p);
  other();
  CERASTES_CHECK(false);  // <- here
  abort();
  return 0;
}

int main(void)
{
  return 0;
}
