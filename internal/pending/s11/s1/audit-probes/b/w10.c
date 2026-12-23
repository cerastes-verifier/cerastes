// Audit B probe w10: a global pointer that is null at the function's entry and given a block before the loop (the eb_/lb_ pair).
// Functions named w* must report an error; c* must verify.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
static struct acc *g1 = NULL;

// the block dropped after the loop
void w10a(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && g1 == NULL && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1))
{
  g1 = (struct acc *)calloc(1, sizeof(struct acc));
  if (g1 == NULL) {
    return;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g1);
    i++;
  }
  g1 = NULL;
}

// the block freed in every iteration
void w10b(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && g1 == NULL && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1))
{
  g1 = (struct acc *)calloc(1, sizeof(struct acc));
  if (g1 == NULL) {
    return;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g1);
    free(g1);
    i++;
  }
  g1 = NULL;
}

// a block allocated and dropped in every iteration beside it
void w10c(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && g1 == NULL && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1))
{
  g1 = (struct acc *)calloc(1, sizeof(struct acc));
  if (g1 == NULL) {
    return;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g1);
    struct acc *t = (struct acc *)calloc(1, sizeof(struct acc));
    if (t != NULL) {
      t->bal = i;
    }
    i++;
  }
  free(g1);
  g1 = NULL;
}

// control (correct)
void c10a(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && g1 == NULL && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1))
{
  g1 = (struct acc *)calloc(1, sizeof(struct acc));
  if (g1 == NULL) {
    return;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g1);
    i++;
  }
  free(g1);
  g1 = NULL;
}
