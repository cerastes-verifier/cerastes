// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 671, C1 (record 0075 item 9, Amended in S16): a `reads` cell of the field of a held group (a `static const int` array read with a variable index), held by the function's own `reads` atom, lent beside a predicate: the lend keeps the text of before question 668
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: verifies in both modes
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

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(const int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  (void)K[i];
  return get(p);
}

int main(void)
{
  return 0;
}
