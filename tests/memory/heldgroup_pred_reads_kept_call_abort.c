// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671, condition (T) (probe n1): a CORRECT program: the callee keeps the share `f` promises back, a call that holds a literal follows, and `f` ends in `abort()`, so it never returns; the lend keeps the own amount (the older text fails the call)
// Pre-registered from record 0075 item 9 (Amended in S16, Commit R-D: conditions (T) and (H)), before any run of the second build: verifies in both modes (as today)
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
  abort();
  return 0;
}

int main(void)
{
  return 0;
}
