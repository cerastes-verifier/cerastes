// Audit B probe w9: 19a's cell place (no token of its own, the structure not used by the loop) beside a null root's part, in a unit that allocates an int array.
// Functions named w* must report an error; c* must verify.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf { int a[4]; };
struct cb { int b; int a[4]; };

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}

// stale check on the cell r writes
void w9a(void)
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
    if (t != NULL) {
      t->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(s->b == 5);
  free(s);
  free(t);
}

// r into t's part where t is not null (t's part holds the cell), else s's cell: stale check on t's part
void w9b(int c)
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
      t->a[2] = 5;
      r = &t->a[2];
    }
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = i + 10;
    if (t != NULL) {
      t->a[0] = i;
    }
    i += 1;
  }
  if (t != NULL) {
    CERASTES_CHECK(t->a[2] == 5);
  }
  free(t);
  free(s);
}

// the structure of r's cell freed in the loop
void w9c(void)
{
  struct cb *s = (struct cb *)calloc(1, sizeof(struct cb));
  if (s == NULL) {
    return;
  }
  struct buf *t = NULL;
  int *r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = i + 10;
    if (t != NULL) {
      t->a[0] = i;
    }
    if (i == 1) {
      free(s);
    }
    i += 1;
  }
  free(t);
}

// controls (correct)
void c9a(void)
{
  struct cb *s = (struct cb *)calloc(1, sizeof(struct cb));
  if (s == NULL) {
    return;
  }
  struct buf *t = NULL;
  int *r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *r = i + 10;
    if (t != NULL) {
      t->a[0] = i;
    }
    i += 1;
  }
  free(s);
  free(t);
}

void c9b(int c)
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
    if (t != NULL) {
      t->a[0] = i;
    }
    i += 1;
  }
  free(t);
  free(s);
}
