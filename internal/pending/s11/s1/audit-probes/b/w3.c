// Audit B probe (wrong): a value place beside a heap array part (site 4a) and parts beside parts (site 3).
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf { int a[4]; };
struct outer { int k; struct buf in; };

// a: a pointer into the part itself, s not null
void w2a(void)
{
  struct buf *s = (struct buf *)calloc(1, sizeof(struct buf));
  if (s == NULL) {
    return;
  }
  s->a[1] = 5;
  int *x = &s->a[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i + 10;
    s->a[0] = i;
    i += 1;
  }
  CERASTES_CHECK(s->a[1] == 5);
  free(s);
}

// b: x points into s's part where s is not null, else to its own block
void w2b(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  int *y = (int *)malloc(sizeof(int));
  if (y == NULL) {
    return;
  }
  *y = 0;
  struct buf *s = NULL;
  int *x = y;
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
    if (s != NULL) {
      s->a[1] = 5;
      x = &s->a[1];
    }
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i + 10;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  if (s != NULL) {
    CERASTES_CHECK(s->a[1] == 5);
  }
  free(s);
  free(y);
}

// d: two structures, s null, x into t's part
void w2d(void)
{
  struct buf *t = (struct buf *)calloc(1, sizeof(struct buf));
  if (t == NULL) {
    return;
  }
  struct buf *s = NULL;
  t->a[0] = 5;
  int *x = &t->a[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i + 10;
    t->a[1] = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(t->a[0] == 5);
  free(t);
  free(s);
}

// e: a nested structure's part beside a null root's part
void w2e(void)
{
  struct outer *o = (struct outer *)calloc(1, sizeof(struct outer));
  if (o == NULL) {
    return;
  }
  struct buf *s = NULL;
  o->in.a[2] = 5;
  int *x = &o->in.a[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i + 10;
    o->in.a[0] = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(o->in.a[2] == 5);
  free(o);
  free(s);
}

// f: x null at the entry, assigned in the loop to a part of s's block
void w2f(void)
{
  struct buf *s = (struct buf *)calloc(1, sizeof(struct buf));
  if (s == NULL) {
    return;
  }
  s->a[1] = 5;
  int *x = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    x = &s->a[1];
    *x = i + 10;
    s->a[0] = i;
    i += 1;
  }
  CERASTES_CHECK(s->a[1] == 5);
  free(s);
}

// h: s null at the entry and assigned in the loop to a new block; x into the old value's part is impossible, x own block
void w2h(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return;
  }
  *x = 5;
  struct buf *s = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s == NULL) {
      s = (struct buf *)calloc(1, sizeof(struct buf));
    }
    if (s != NULL) {
      s->a[0] = i;
      x = &s->a[0];
    }
    *x = i + 10;
    i += 1;
    free(s);
    s = NULL;
    x = NULL;
  }
  free(s);
}

// c: a parameter's cell beside a parameter's part; s freed in every iteration
void w2c(int *x, struct buf *s)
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
    }
    free(s);
    i += 1;
  }
}

// g: x into s's part, used after s is freed
void w2g(void)
{
  struct buf *s = (struct buf *)calloc(1, sizeof(struct buf));
  if (s == NULL) {
    return;
  }
  int *x = &s->a[1];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i;
    i += 1;
  }
  free(s);
  *x = 1;
}

// the unit switch: an int array is allocated in this unit (record 0065 item 19: int is array-allocated)
int *mk(int n)
    CERASTES_REQUIRES(1 <= n && n <= 16)
{
  int *r = (int *)malloc((size_t)n * sizeof(int));
  return r;
}

