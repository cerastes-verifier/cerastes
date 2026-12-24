#include <cerastes.h>
#include <stddef.h>

struct node {
  struct node *next;
  int value;
};

void set_null(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  *n = NULL;
}

/* a loop that only reads the address-taken local */
void loop_cell_read(int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  struct node *p = NULL;
  set_null(&p);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    CERASTES_CHECK(p == NULL);
    ++i;
  }
  CERASTES_CHECK(p == NULL);
}
