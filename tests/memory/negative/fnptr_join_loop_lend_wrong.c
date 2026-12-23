// expect: error invariant-preserved @ L41
// expect: error check @ L76
// expect: error check @ L79
// expect: error null-dereference @ L99
// expect: error null-dereference @ L120
// mode: c23, c++20
// twin: tests/memory/fnptr_join_loop_lend.c
// Pins: Audit M S1 (p1_bad.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): five false claims, one per function or place
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };

typedef void bump_fn(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a))
{
  a->bal = 1;
}


int fa(bump_fn *b, struct acc *o, int n)
    CERASTES_REQUIRES(b != NULL && (o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return -1;
  }
  if (o != NULL) {
    o->n = 7;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(o == NULL || o->n == 7)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    b(q);
    if (o != NULL) {
      b(o);
    }
    i++;
  }
  free(q);
  free(o);
  return 0;
}


int fb(bump_fn *b, struct acc *o, int n)
    CERASTES_REQUIRES(b != NULL && (o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return -1;
  }
  if (o != NULL) {
    o->n = 7;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(o == NULL || o->n == 7)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    b(q);
    if (o != NULL) {
      o->bal = i;
    }
    CERASTES_CHECK(i < 0);  // <- here
    i++;
  }
  CERASTES_CHECK(q->bal == 0);  // <- here
  free(q);
  free(o);
  return 0;
}


int fc(bump_fn *b, struct acc *o, int n)
    CERASTES_REQUIRES(b != NULL && (o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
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
    b(q);
    o->bal = i;  // <- here
    i++;
  }
  free(q);
  free(o);
  return 0;
}


int fd(bump_fn *b, struct acc *o, int n)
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
    b(q);  // <- here
    i++;
  }
  free(q);
  free(o);
  return 0;
}
