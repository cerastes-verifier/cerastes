// Audit B probe w1: wrong programs beside a null root (token sites). Every function must report an error.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
void take(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a));

// w1a: the block freed in the iteration, beside a null local root
int w1a(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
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
    free(q);
    i++;
  }
  return 0;
}

// w1b: o null at entry, assigned in the loop to q's block; freed through both after the loop
int w1b(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    o = q;
    o->bal = i;
    i++;
  }
  free(o);
  free(q);
  return 0;
}

// w1c: o null at entry, assigned in the loop to a new block each iteration, never freed
int w1c(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    o = (struct acc *)calloc(1, sizeof(struct acc));
    if (o != NULL) {
      o->bal = i;
    }
    i++;
  }
  free(q);
  return 0;
}

// w1d: the block handed on in the iteration, beside a null local root
int w1d(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      o->bal = i;
    }
    take(q);
    i++;
  }
  return 0;
}

// w1e: freed before a break and again after the loop
int w1e(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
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
    if (i == 3) {
      free(q);
      break;
    }
    i++;
  }
  free(q);
  return 0;
}

// w1f: a return in the loop that drops q
int w1f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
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
    if (i == 3) {
      return 1;
    }
    i++;
  }
  free(q);
  return 0;
}

// w1g: a continue that drops a block allocated in the iteration
int w1g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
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
    struct acc *t = (struct acc *)calloc(1, sizeof(struct acc));
    if (t != NULL) {
      t->bal = i;
      continue;
    }
  }
  free(q);
  return 0;
}

// w1h: a parameter that may be null, freed in every iteration, beside a local block
int w1h(struct acc *p, int n)
    CERASTES_REQUIRES((p == NULL || cerastes_owns_block(p)) && 0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(p);
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    free(p);
    i++;
  }
  free(q);
  return 0;
}

// w1i: two roots that are one block, both non-null; freed twice after the loop
int w1i(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  struct acc *o = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    o->bal = i;
    i++;
  }
  free(o);
  free(q);
  return 0;
}

// w1j: a root that is null on one path only; used after the free on the other
int w1j(int n, int c)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  struct acc *o = NULL;
  if (c != 0) {
    o = q;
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
  free(q);
  if (o != NULL) {
    o->bal = 1;
  }
  return 0;
}

// w1k: two null roots; the block moves to one of them and is freed, q set to null
int w1k(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o1 = NULL;
  struct acc *o2 = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (q != NULL) {
      bump(q);
    }
    o1 = q;
    o2 = o1;
    q = NULL;
    free(o2);
    i++;
  }
  return 0;
}

// w1m: main's end still holds the block
int main(void)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    bump(q);
    if (o != NULL) {
      o->bal = i;
    }
    i++;
  }
  return 0;
}
