// Audit LB probe: shapes the corpus does not hold (two loops, nested loops, continue, a loaded root, a global root, main's end)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
struct holder { struct acc *x; int k; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

// two loops in one function
int two(struct acc *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    i++;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) {
    bump(q);
    j++;
  }
  free(q);
  free(o);
  return 0;
}

// nested loops
int nested(struct acc *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n)
    CERASTES_DECREASES(n - j)
    while (j < n) {
      bump(q);
      j++;
    }
    i++;
  }
  free(q);
  free(o);
  return 0;
}

// continue and break
int cont(struct acc *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
    if (i == 3) {
      continue;
    }
    if (i == 50) {
      break;
    }
    bump(q);
  }
  free(q);
  free(o);
  return 0;
}

// a loaded root beside a local
int loaded(struct holder *h, int n)
    CERASTES_REQUIRES(cerastes_owns_block(h) && (h->x == NULL || cerastes_owns_block(h->x)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_block(h) && (h->x == NULL || cerastes_owns_block(h->x)))
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (h->x != NULL) {
      bump(h->x);
    }
    i++;
  }
  free(q);
  return 0;
}

struct acc *g;

// a global root beside a local
int global_root(int n)
    CERASTES_REQUIRES((g == NULL || cerastes_owns_block(g)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(g == NULL || cerastes_owns_block(g))
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (g != NULL) {
      bump(g);
    }
    i++;
  }
  free(q);
  return 0;
}

int main(void)
{
  struct acc *o = (struct acc *)calloc(1, sizeof(struct acc));
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    bump(q);
    if (o != NULL) {
      bump(o);
    }
    i++;
  }
  free(q);
  free(o);
  return 0;
}
