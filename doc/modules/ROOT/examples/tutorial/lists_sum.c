// expect: verified
// expect: native-ok
// mode: c23, c++20
// A recursion over the list: the sum is a `long long` bounded by the count, and the measure `nodes_count(n)` shrinks with each call.
// tag::source[]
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

struct node *list_new(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *list_push(struct node *n, int value)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  m->value = value;
  CERASTES_FOLD(nodes(m));
  return m;
}

long long list_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) &&
                        (long long)INT_MIN * nodes_count(n) <= r && r <= (long long)INT_MAX * nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))
{
  long long result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    result = list_sum(next);
    result += n->value;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}

void list_free(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    list_free(next);
  }
}

int main(void)
{
  struct node *l0 = list_new();
  struct node *l1 = list_push(l0, 10);
  struct node *l2 = list_push(l1, 20);
  long long s = list_sum(l2);
  list_free(l2);
  (void)s;
  return 0;
}
// end::source[]
