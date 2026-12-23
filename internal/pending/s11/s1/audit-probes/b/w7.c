// Audit B probe w7: where Parts A and B meet (a unit that allocates an int array: 19a's cell place and the range place beside a null root's part).
// Functions named w* must report an error; c* must verify.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf { int a[4]; };
struct cb { int b; int a[4]; };
struct acc { int bal; int n; };
struct two { struct acc *x; struct acc *y; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

// a pointer to a cell member of a heap structure, beside a null root with a part: stale check
void w7a(void)
{
  struct cb *s = (struct cb *)calloc(1, sizeof(struct cb));
  if (s == NULL) {
    return;
  }
  struct buf *t = NULL;
  s->b = 5;
  int *r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = i + 10;
    s->a[0] = i;
    if (t != NULL) {
      t->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(s->b == 5);
  free(s);
  free(t);
}

// an int array block, a pointer into it, beside a root with a part that may be null: stale check
void w7b(int c, int m)
    CERASTES_REQUIRES(0 <= c && c <= 1 && 2 <= m && m <= 100)
{
  int *x = (int *)malloc(m * sizeof(int));
  if (x == NULL) {
    return;
  }
  x[0] = 0;
  x[1] = 5;
  int *y = &x[1];
  struct buf *s = NULL;
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *y = i + 10;
    x[0] = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(x[1] == 5);
  free(x);
  free(s);
}

// r points into the part of t where t is not null, else to s's cell member: t freed in the loop, r used after
void w7c(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  struct cb *s = (struct cb *)calloc(1, sizeof(struct cb));
  if (s == NULL) {
    return;
  }
  struct buf *t = NULL;
  int *r = &s->b;
  if (c == 1) {
    t = (struct buf *)calloc(1, sizeof(struct buf));
    if (t != NULL) {
      r = &t->a[2];
    }
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = i + 10;
    i += 1;
  }
  free(t);
  *r = 1;
  free(s);
}

// a loaded root null at the function's entry, set to the other root's block before the loop; both freed after
void w7d(struct two *h, int n)
    CERASTES_REQUIRES(cerastes_owns(*h) && h->x == NULL && cerastes_owns_block(h->y) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*h))
{
  h->x = h->y;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(h->y);
    h->x->bal = i;
    i++;
  }
  free(h->y);
  free(h->x);
}

// controls (correct)
void c7a(void)
{
  struct cb *s = (struct cb *)calloc(1, sizeof(struct cb));
  if (s == NULL) {
    return;
  }
  struct buf *t = NULL;
  s->b = 5;
  int *r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = i + 10;
    s->a[0] = i;
    if (t != NULL) {
      t->a[0] = i;
    }
    i += 1;
  }
  free(s);
  free(t);
}

void c7b(int c, int m)
    CERASTES_REQUIRES(0 <= c && c <= 1 && 2 <= m && m <= 100)
{
  int *x = (int *)malloc(m * sizeof(int));
  if (x == NULL) {
    return;
  }
  x[0] = 0;
  x[1] = 5;
  int *y = &x[1];
  struct buf *s = NULL;
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *y = i + 10;
    x[0] = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  free(x);
  free(s);
}

void c7c(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  struct cb *s = (struct cb *)calloc(1, sizeof(struct cb));
  if (s == NULL) {
    return;
  }
  struct buf *t = NULL;
  int *r = &s->b;
  if (c == 1) {
    t = (struct buf *)calloc(1, sizeof(struct buf));
    if (t != NULL) {
      r = &t->a[2];
    }
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = i + 10;
    i += 1;
  }
  free(t);
  free(s);
}
