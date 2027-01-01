#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int cnt(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 3)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + cnt(n->next));
}
CERASTES_PURE int head(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}
// at most three nodes; every value after a node is 0 or 1
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cnt(n->next) < 3 && 0 <= head(n->next) && head(n->next) < 2);
}

static struct node *fresh(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 0;
  return m;
}
// the count clause
struct node *push_count_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n) && 0 <= head(n) && head(n) < 2)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *m = fresh();
  m->next = n;
  CERASTES_FOLD(nodes(m));
  return m;
}
// the value clause
struct node *push_value_bad(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n) && cnt(n) < 3)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *m = fresh();
  m->next = n;
  m->value = v;
  CERASTES_FOLD(nodes(m));
  return m;
}
struct node *push_ok(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n) && cnt(n) < 3 && 0 <= head(n) && head(n) < 2)
    CERASTES_ENSURES(r, nodes(r) && cnt(r) == cerastes_old_value(cnt(n)) + 1 && head(r) == v)
{
  struct node *m = fresh();
  m->next = n;
  m->value = v;
  CERASTES_FOLD(nodes(m));
  return m;
}
// the second node is changed inside, then both are folded
void second_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  if (n == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(n));
  struct node *m = n->next;
  if (m != NULL) {
    CERASTES_UNFOLD(nodes(m));
    m->value = 50;
    CERASTES_FOLD(nodes(m));
  }
  CERASTES_FOLD(nodes(n));
}
void second_ok(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  if (n == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(n));
  struct node *m = n->next;
  if (m != NULL) {
    CERASTES_UNFOLD(nodes(m));
    m->value = 1;
    CERASTES_FOLD(nodes(m));
  }
  CERASTES_FOLD(nodes(n));
}
// a callee that says nothing of the value
void set_head(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  if (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n->value = v;
    CERASTES_FOLD(nodes(n));
  }
}
void callee_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  if (n == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(n));
  struct node *m = n->next;
  set_head(m, 99);
  CERASTES_FOLD(nodes(n));
}
// the head's own value is not bounded by its own clause
int own_value_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r < 2)
{
  int r = 0;
  if (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    r = n->value;
    struct node *m = n->next;
    free(n);
    if (m != NULL) {
      CERASTES_UNFOLD(nodes(m));
      struct node *k = m->next;
      free(m);
      if (k != NULL) {
        CERASTES_UNFOLD(nodes(k));
        struct node *j = k->next;
        free(k);
        CERASTES_CHECK(j == NULL || cnt(j) >= 0);
        if (j != NULL) {
          abort();
        }
      }
    }
  }
  return r;
}
int main(void)
{
  return 0;
}
