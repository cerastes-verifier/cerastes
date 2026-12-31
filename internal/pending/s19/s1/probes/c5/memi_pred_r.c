#include <cerastes.h>
#include <stddef.h>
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
static const int A[2] = {1, 2};
struct s { int c; };
void getm(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(p->c))
    CERASTES_ENSURES(cerastes_reads(p->c))
{
  (void)p;
}
int f(struct s *p)
    CERASTES_REQUIRES(cerastes_reads(p->c))
    CERASTES_ENSURES(r, cerastes_reads(p->c))
{
  const int *q = A;
  (void)q[0];
  getm(p);
  return 0;
}
int main(void)
{
  return 0;
}
