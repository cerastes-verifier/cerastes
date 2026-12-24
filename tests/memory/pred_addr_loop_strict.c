// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: one instance over a cell beside one of the same predicate over a plain holder, of a predicate that does not hold for null: the strict row
// Pre-registered from record 0076 item 23 before Part B1's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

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

struct box {
  int tag;
};

CERASTES_PREDICATE bool box(struct box *b)
{
  return cerastes_owns_block(b);
}

struct box *make_box(void)
    CERASTES_ENSURES(r, box(r))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  b->tag = 0;
  CERASTES_FOLD(box(b));
  return b;
}

void free_box(struct box *b)
    CERASTES_REQUIRES(box(b))
{
  CERASTES_UNFOLD(box(b));
  free(b);
}

void retag(struct box **b)
    CERASTES_REQUIRES(cerastes_owns(*b) && box(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && box(*b))
{
  struct box *x = *b;
  CERASTES_UNFOLD(box(x));
  x->tag = 1;
  CERASTES_FOLD(box(x));
}

void spin(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  struct box *cur = make_box();
  struct box *other = make_box();
  int i = 0;
  CERASTES_INVARIANT(box(cur) && box(other) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    retag(&cur);
    ++i;
  }
  free_box(cur);
  free_box(other);
}

int main(void)
{
  spin(2);
  return 0;
}
