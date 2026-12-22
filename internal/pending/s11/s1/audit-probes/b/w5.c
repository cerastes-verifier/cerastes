// Audit B probe w5: loaded roots and global pointers (site 1, add_token). Functions named w* must report an error; c* must verify.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
void take(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a));
struct two { struct acc *x; struct acc *y; };

// the maybe-null loaded root freed in every iteration
void w5a(struct two *h, int n)
    CERASTES_REQUIRES(cerastes_owns(*h) && (h->x == NULL || cerastes_owns_block(h->x)) && cerastes_owns_block(h->y) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*h))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(h->y);
    free(h->x);
    i++;
  }
  free(h->y);
}

// the borrowed block handed on in the loop
void w5b(struct two *h, int n)
    CERASTES_REQUIRES(cerastes_owns(*h) && (h->x == NULL || cerastes_owns_block(h->x)) && cerastes_owns_block(h->y) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*h))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (h->x != NULL) {
      h->x->bal = i;
    }
    take(h->y);
    i++;
  }
  free(h->x);
}

// both blocks freed after the loop, h->y twice
void w5c(struct two *h, int n)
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
    i++;
  }
  free(h->y);
  free(h->x);
  free(h->y);
}

// two loaded roots that may both be null; h->y never freed
void w5d(struct two *h, int n)
    CERASTES_REQUIRES(cerastes_owns(*h) && (h->x == NULL || cerastes_owns_block(h->x)) && (h->y == NULL || cerastes_owns_block(h->y)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*h))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (h->y != NULL) {
      bump(h->y);
    }
    if (h->x != NULL) {
      h->x->bal = i;
    }
    i++;
  }
  free(h->x);
}

// through a pointer to a pointer: *pp may be null, q's block freed in the loop
void w5e(struct acc **pp, struct acc *q, int n)
    CERASTES_REQUIRES(cerastes_owns(*pp) && (*pp == NULL || cerastes_owns_block(*pp)) && cerastes_owns_block(q) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*pp))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (*pp != NULL) {
      (*pp)->bal = i;
    }
    free(q);
    i++;
  }
  free(*pp);
}

// controls (correct)
void c5d(struct two *h, int n)
    CERASTES_REQUIRES(cerastes_owns(*h) && (h->x == NULL || cerastes_owns_block(h->x)) && (h->y == NULL || cerastes_owns_block(h->y)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*h))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (h->y != NULL) {
      bump(h->y);
    }
    if (h->x != NULL) {
      h->x->bal = i;
    }
    i++;
  }
  free(h->x);
  free(h->y);
}

void c5e(struct acc **pp, struct acc *q, int n)
    CERASTES_REQUIRES(cerastes_owns(*pp) && (*pp == NULL || cerastes_owns_block(*pp)) && cerastes_owns_block(q) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(*pp))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (*pp != NULL) {
      (*pp)->bal = i;
    }
    i++;
  }
  free(q);
  free(*pp);
}
