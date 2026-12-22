// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671: a CORRECT program the older text rejects: the function holds `reads(*p)`, a predicate is declared, the callee keeps the share and the function does not promise it back; the lend must leave the literal's share whole
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: verifies in both modes (as today); the rule as filed (C1) reports `permission`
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

void f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)"abc"[0];
  keepr(p);
}

int main(void)
{
  return 0;
}
