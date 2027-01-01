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
CERASTES_PREDICATE bool other(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}
// two instances in, one out
void drop_one_bad(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a))
{
  (void)a;
  (void)b;
}
void keep_both_ok(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
}
// the result is null on one path and the list stays behind
struct node *null_path_bad(struct node *a, int c)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_ENSURES(r, nodes(r))
{
  if (c > 3) {
    struct node *e = NULL;
    CERASTES_FOLD(nodes(e));
    return e;
  }
  return a;
}
struct node *null_path_ok(struct node *a, int c)
    CERASTES_REQUIRES(nodes(a))
    CERASTES_ENSURES(r, nodes(r))
{
  if (c > 3 && a == NULL) {
    return a;
  }
  return a;
}
// another predicate of the same structure is handed back
void other_pred_bad(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && other(b))
    CERASTES_ENSURES(other(b))
{
  (void)a;
  (void)b;
}
// a block that the ensures hands back under a condition
void guard_block_bad(int *p, int keep)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(keep == 0 || cerastes_owns_block(p))
{
  (void)p;
  (void)keep;
}
void guard_block_ok(int *p, int keep)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(keep == 0 || cerastes_owns_block(p))
{
  if (keep == 0) {
    free(p);
  }
}
int main(void)
{
  return 0;
}
