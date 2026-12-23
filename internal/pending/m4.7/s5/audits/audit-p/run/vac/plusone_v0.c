// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the map of VeriFast's `examples/functions/functions.c` with a contract type that says what the function does, and `main`'s two checks of the original (11 and 6) proved: what the port verifast/functions.c leaves out (question 709). The type's `ensures(r, x < INT_MAX && r == x + 1)` has no `requires`, because `plusOne` aborts on `INT_MAX` (as in the port), so the list carries no bound on its values. The mapped list is stated by the recursive `pure` function `seq_succ` over the sequence of values; its length `ensures` and one written step (`seq_succ([5]) == [6]`) are what gives the second element (a recursive function is unfolded once per term). Twins: negative/fnptr_map_plus_one_*.c
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

struct list {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PREDICATE bool list(struct list *l)
{
  return cerastes_owns_block(l) && nodes(l->head);
}

CERASTES_PURE cerastes_seq(int) list_values(struct list *l)
    CERASTES_REQUIRES(list(l))
{
  return cerastes_unfolding(list(l), node_values(l->head));
}

struct list *create_list(void)
    CERASTES_ENSURES(r, list(r) && list_values(r) == cerastes_seq_empty(int))
{
  struct list *l = (struct list *)malloc(sizeof(struct list)); CERASTES_CHECK(1 == 0);
  if (l == NULL) {
    abort();
  }
  l->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(list(l));
  return l;
}

void addFirst(struct list *l, int x)
    CERASTES_REQUIRES(list(l))
    CERASTES_ENSURES(list(l) && list_values(l) == cerastes_seq_concat(cerastes_seq_of(int, x), cerastes_old_value(list_values(l))))
{
  CERASTES_UNFOLD(list(l));
  struct node *n = (struct node *)malloc(sizeof(struct node)); CERASTES_CHECK(1 == 0);
  if (n == NULL) {
    abort();
  }
  n->value = x;
  n->next = l->head;
  l->head = n;
  CERASTES_FOLD(nodes(n));
  CERASTES_FOLD(list(l));
}

int nodes_ith(struct node *n, int i)
    CERASTES_REQUIRES(nodes(n) && 0 <= i && i < cerastes_seq_len(node_values(n)))
    CERASTES_ENSURES(r, nodes(n) && node_values(n) == cerastes_old_value(node_values(n)) && r == cerastes_seq_at(cerastes_old_value(node_values(n)), i))
    CERASTES_DECREASES(i);

int list_ith(struct list *l, int i)
    CERASTES_REQUIRES(list(l) && 0 <= i && i < cerastes_seq_len(list_values(l)))
    CERASTES_ENSURES(r, list(l) && list_values(l) == cerastes_old_value(list_values(l)) && r == cerastes_seq_at(cerastes_old_value(list_values(l)), i))
{
  CERASTES_UNFOLD(list(l));
  struct node *head = l->head;
  int tmp = nodes_ith(head, i); CERASTES_CHECK(1 == 0);
  CERASTES_FOLD(list(l));
  return tmp;
}

int nodes_ith(struct node *n, int i)
{
  CERASTES_UNFOLD(nodes(n));
  if (i == 0) {
    int tmp = n->value;
    CERASTES_FOLD(nodes(n)); CERASTES_CHECK(1 == 0);
    return tmp;
  } else {
    struct node *next = n->next;
    int j = i - 1;
    int tmp = nodes_ith(next, j);
    CERASTES_FOLD(nodes(n));
    return tmp;
  }
}

void dispose_list(struct list *l)
    CERASTES_REQUIRES(list(l))
{
  CERASTES_UNFOLD(list(l));
  struct node *current = l->head;
  CERASTES_INVARIANT(nodes(current))
  CERASTES_DECREASES(cerastes_seq_len(node_values(current)))
  while (current != NULL) {
    CERASTES_UNFOLD(nodes(current));
    struct node *oldCurrent = current;
    current = current->next;
    free(oldCurrent); CERASTES_CHECK(1 == 0);
  }
  CERASTES_UNFOLD(nodes(current));
  free(l);
}

typedef int fmap(int x)
    CERASTES_ENSURES(r, x < INT_MAX && r == x + 1);

int plusOne(int x)
    CERASTES_ENSURES(r, x < INT_MAX && r == x + 1)
{
  if (x == INT_MAX) {
    abort();
  }
  int tmp = x + 1; CERASTES_CHECK(1 == 0);
  return tmp;
}

CERASTES_PURE cerastes_seq(int) seq_succ(cerastes_seq(int) s)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, cerastes_seq_at(s, 0) < INT_MAX ? cerastes_seq_at(s, 0) + 1 : 0), seq_succ(cerastes_seq_drop(s, 1)));
}

void maprec(struct node *n, fmap *f)
    CERASTES_REQUIRES(nodes(n) && f != NULL)
    CERASTES_ENSURES(nodes(n) && node_values(n) == seq_succ(cerastes_old_value(node_values(n))))
    CERASTES_DECREASES(cerastes_seq_len(node_values(n)));

void map(struct list *l, fmap *f)
    CERASTES_REQUIRES(list(l) && f != NULL)
    CERASTES_ENSURES(list(l) && list_values(l) == seq_succ(cerastes_old_value(list_values(l))))
{
  CERASTES_UNFOLD(list(l));
  struct node *head = l->head;
  maprec(head, f); CERASTES_CHECK(1 == 0);
  CERASTES_FOLD(list(l));
}

void maprec(struct node *n, fmap *f)
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(n)); CERASTES_CHECK(1 == 0);
  } else {
    int newVal = f(n->value);
    n->value = newVal;
    struct node *next = n->next;
    maprec(next, f);
    CERASTES_FOLD(nodes(n));
  }
}

int main(void)
{
  struct list *l = create_list(); CERASTES_CHECK(1 == 0);
  addFirst(l, 5);
  addFirst(l, 10);
  map(l, plusOne);
  CERASTES_CHECK(seq_succ(cerastes_seq_of(int, 5)) == cerastes_seq_of(int, 6));
  int tmp = list_ith(l, 0);
  CERASTES_CHECK(tmp == 11);
  int tmp2 = list_ith(l, 1);
  CERASTES_CHECK(tmp2 == 6);
  (void)tmp;
  (void)tmp2;
  dispose_list(l);
  return 0;
}
