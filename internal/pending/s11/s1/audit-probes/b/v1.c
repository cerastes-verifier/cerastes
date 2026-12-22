// Audit B probe v1: vacuity. Every function holds a false check (in the loop body, or after the loop): each must be reported.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
struct buf { int a[4]; };
struct two { struct acc *x; struct acc *y; };

// shape 1 (token, a local beside a parameter that may be null): false check in the body
int v1a(struct acc *o, int n)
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
    if (o != NULL) {
      o->bal = i;
    }
    CERASTES_CHECK(i >= n);
    i++;
  }
  free(q);
  free(o);
  return 0;
}

// shape 1: false check after the loop
int v1b(struct acc *o, int n)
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
    if (o != NULL) {
      o->bal = i;
    }
    i++;
  }
  CERASTES_CHECK(i != n);
  free(q);
  free(o);
  return 0;
}

// shape 2 (a cell beside a part of a root that may be null): false check in the body
void v1c(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return;
  }
  *x = 0;
  struct buf *s = NULL;
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    CERASTES_CHECK(i >= 3);
    i += 1;
  }
  free(s);
  free(x);
}

// shape 2: false check after the loop
void v1d(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return;
  }
  *x = 0;
  struct buf *s = NULL;
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(i != 3);
  free(s);
  free(x);
}

// shape 3 (loaded roots): false check in the body and after the loop
void v1e(struct two *h, int n)
    CERASTES_REQUIRES(cerastes_owns(*h) && (h->x == NULL || cerastes_owns_block(h->x)) && cerastes_owns_block(h->y) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*h))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(h->y);
    if (h->x != NULL) {
      h->x->bal = i;
    }
    CERASTES_CHECK(i >= n);
    i++;
  }
  CERASTES_CHECK(i != n);
  free(h->y);
  free(h->x);
}

// shape 4 (parameters: a cell beside a part): false check in the body where s is null, and after the loop
void v1f(int *x, struct buf *s)
    CERASTES_REQUIRES(cerastes_owns(*x) && (s == NULL || cerastes_owns_block(s)))
    CERASTES_ENSURES(cerastes_owns(*x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i;
    if (s != NULL) {
      s->a[0] = i;
    } else {
      CERASTES_CHECK(i >= 3);
    }
    i += 1;
  }
  if (s == NULL) {
    CERASTES_CHECK(i != 3);
  }
  free(s);
}
