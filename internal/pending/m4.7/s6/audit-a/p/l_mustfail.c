#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
struct cell {
  int x;
};
CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}
CERASTES_PURE int cell_val(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}
int cell_put(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c) && -1000 <= v && v <= 1000)
    CERASTES_ENSURES(r, cell(c) && cell_val(c) == v && r == v)
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
  return v;
}
struct node {
  struct node *next;
  int value;
};
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}
void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}
void ok_once(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    nodes_dispose(n->next);
    free(n);
  }
}
void twice(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    nodes_dispose(n->next);
    nodes_dispose(n->next);
    free(n);
  }
}
void folded(struct node *n)
    CERASTES_REQUIRES(nodes(n) && n != NULL)
{
  nodes_dispose(n->next);
  nodes_dispose(n);
}
void after_free(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *keep = n->next;
    free(n);
    nodes_dispose(n->next);
    (void)keep;
  }
}
int falsecheck(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  int x = cell_put(c, i + 1);
  CERASTES_CHECK(x == i + 2);
  return x;
}
int truecheck(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c) && r == i + 1)
{
  int x = i;
  x = cell_put(c, x + 1);
  CERASTES_CHECK(x == i + 1);
  CERASTES_CHECK(cell_val(c) == i + 1);
  return cell_put(c, x + 0);
}
int stale(struct cell *c, int i)
    CERASTES_REQUIRES(cell(c) && 0 <= i && i < 10)
    CERASTES_ENSURES(r, cell(c))
{
  int x = i;
  x = cell_put(c, x + 1);
  x = cell_put(c, x + 1);
  CERASTES_CHECK(x == i + 1);
  return x;
}
