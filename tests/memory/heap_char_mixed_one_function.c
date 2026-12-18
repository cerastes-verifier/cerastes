// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (f) (il-analyst-h's mixed unit, one function): a COUNTED `char` block and a one-object `char` owner (`lettered_push`) live in one function `mixed`: the block is written, the owner built on `rest`, the block read and freed, the list disposed; both verify
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: the time (as heap_char_mixed_two_functions.c)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct lettered {
  CERASTES_OWNING struct lettered *next;
  CERASTES_OWNING char *val;
};

struct lettered *lettered_push(struct lettered *rest, int v)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct lettered *c = (struct lettered *)malloc(sizeof(struct lettered));
  if (c == NULL) {
    abort();
  }
  char *n = (char *)malloc(sizeof(char));
  if (n == NULL) {
    abort();
  }
  *n = 'a';
  (void)v;
  c->next = rest;
  c->val = n;
  return c;
}

void lettered_dispose(struct lettered *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    struct lettered *next = c->next;
    char *val = c->val;
    free(val);
    free(c);
    c = next;
  }
}

int mixed(int n, struct lettered *rest)
    CERASTES_REQUIRES(1 <= n && n <= 100 && (rest == NULL || cerastes_owns_block(rest)))
    CERASTES_ENSURES(r, r == 4 || r == -1)
{
  char *q = (char *)malloc(n);
  if (q == NULL) {
    lettered_dispose(rest);
    return -1;
  }
  q[0] = 4;
  struct lettered *c = lettered_push(rest, 5);
  int w = q[0];
  free(q);
  lettered_dispose(c);
  return w;
}
