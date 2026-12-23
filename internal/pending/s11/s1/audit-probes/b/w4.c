// Audit B probe w4: parts beside parts (site 3). Functions named w* must report an error; c* must verify.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf { int a[4]; };
struct buf2 { int k; int b[4]; };

// two roots that are one block, both non-null: a write through t is a write to s's part
void w4a(void)
{
  struct buf *s = (struct buf *)calloc(1, sizeof(struct buf));
  if (s == NULL) {
    return;
  }
  struct buf *t = s;
  s->a[1] = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s->a[0] = i;
    t->a[1] = i + 10;
    i += 1;
  }
  CERASTES_CHECK(s->a[1] == 5);
  free(s);
}

// t null at the entry, assigned in the loop to s's block
void w4b(void)
{
  struct buf *s = (struct buf *)calloc(1, sizeof(struct buf));
  if (s == NULL) {
    return;
  }
  struct buf *t = NULL;
  s->a[1] = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s->a[0] = i;
    t = s;
    t->a[1] = i + 10;
    i += 1;
  }
  CERASTES_CHECK(s->a[1] == 5);
  free(s);
}

// s null at the entry (declared first), t's block freed through s after the loop as well
void w4c(void)
{
  struct buf *s = NULL;
  struct buf *t = (struct buf *)calloc(1, sizeof(struct buf));
  if (t == NULL) {
    return;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t->a[1] = i + 10;
    if (s != NULL) {
      s->a[0] = i;
    }
    s = t;
    i += 1;
  }
  free(s);
  free(t);
}

// two structure types with one element type: u's part freed in the loop beside a null s
void w4d(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  struct buf *s = NULL;
  struct buf2 *u = (struct buf2 *)calloc(1, sizeof(struct buf2));
  if (u == NULL) {
    return;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    u->b[1] = i + 10;
    if (s != NULL) {
      s->a[0] = i;
    }
    free(u);
    i += 1;
  }
}

// parameters: s may be null, t's part read after the loop with a stale value
void w4e(struct buf *s, struct buf *t)
    CERASTES_REQUIRES((s == NULL || cerastes_owns_block(s)) && cerastes_owns_block(t))
{
  t->a[1] = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t->a[1] = i + 10;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  CERASTES_CHECK(t->a[1] == 5);
  free(s);
  free(t);
}

// controls (correct)
void c4a(void)
{
  struct buf *s = (struct buf *)calloc(1, sizeof(struct buf));
  if (s == NULL) {
    return;
  }
  struct buf *t = s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s->a[0] = i;
    t->a[1] = i + 10;
    i += 1;
  }
  free(s);
}

void c4d(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  struct buf *s = NULL;
  struct buf2 *u = (struct buf2 *)calloc(1, sizeof(struct buf2));
  if (u == NULL) {
    return;
  }
  if (c == 1) {
    s = (struct buf *)calloc(1, sizeof(struct buf));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    u->b[1] = i + 10;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  free(u);
  free(s);
}

void c4e(struct buf *s, struct buf *t)
    CERASTES_REQUIRES((s == NULL || cerastes_owns_block(s)) && cerastes_owns_block(t))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t->a[1] = i + 10;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  free(s);
  free(t);
}
