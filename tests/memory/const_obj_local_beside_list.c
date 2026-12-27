// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a frozen array in a function that holds an owned list (a program that declares a predicate runs Silicon with --exhaleMode=2): the array is frozen, read and lent across an unfold and a fold of the list, and both are given back
// Pre-registered from record 0078 item 2 (Part L) and counsel report 1 (Q1, "Evidence"), before any run of this file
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

static int last(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && n <= 3)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[n - 1])
{
  return a[n - 1];
}

int use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && r == 3)
{
  const int a[3] = {1, 2, 3};
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    n->value = a[1];
  }
  CERASTES_FOLD(nodes(n));
  CERASTES_CHECK(a[0] == 1 && a[2] == 3);
  return last(a, 3);
}
