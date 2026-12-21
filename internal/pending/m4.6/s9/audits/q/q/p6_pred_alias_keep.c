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

char g(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  char d = "abc"[2];
  (void)d;
  return *p;
}

char f(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  char c = "abc"[1];
  (void)c;
  return g(p);
}

int h(void)
{
  const char *q = "abc";
  char v = f(q);
  (void)v;
  return 0;
}

int main(void)
{
  return 0;
}
