// Audit B probe w11: an owning local (an owner's value) beside a block held through a plain local and a null root.
// Functions named w* must report an error; c* should verify.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

// the owner is null at the entry and takes q's block in the loop; freed through both after it
int w11a(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  CERASTES_OWNING struct acc *v = NULL;
  struct acc *o = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (o != NULL) {
      o->bal = i;
    }
    if (i == 2 && v == NULL) {
      v = q;
    }
    i++;
  }
  free(v);
  free(q);
  return 0;
}

// the owner is given a new block in every iteration without releasing the old one
int w11b(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  CERASTES_OWNING struct acc *v = NULL;
  struct acc *o = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (o != NULL) {
      o->bal = i;
    }
    v = (struct acc *)calloc(1, sizeof(struct acc));
    i++;
  }
  free(v);
  free(q);
  return 0;
}

// the owner holds a block, the plain local is null at the entry and set to the owner's block; freed through both
int w11c(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  CERASTES_OWNING struct acc *v = (struct acc *)calloc(1, sizeof(struct acc));
  if (v == NULL) {
    return -1;
  }
  struct acc *o = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && v != NULL)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(v);
    o = v;
    o->bal = i;
    i++;
  }
  free(o);
  free(v);
  return 0;
}

// controls (correct)
int c11a(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  CERASTES_OWNING struct acc *v = NULL;
  struct acc *o = NULL;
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
  free(v);
  free(q);
  return 0;
}

int c11c(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  CERASTES_OWNING struct acc *v = (struct acc *)calloc(1, sizeof(struct acc));
  if (v == NULL) {
    return -1;
  }
  struct acc *o = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && v != NULL)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(v);
    o = v;
    o->bal = i;
    i++;
  }
  free(v);
  return 0;
}
