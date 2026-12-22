// Audit B probe w6: global pointers (the eb_/lb_ pair). Functions named w* must report an error; c* must verify.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
static struct acc *g1 = NULL;
static struct acc *g2 = NULL;

// g1 may be null; g2's block freed in every iteration
void w6a(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_owns(g2) && (g1 == NULL || cerastes_owns_block(g1)) && cerastes_owns_block(g2) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1) && cerastes_owns(g2) && (g1 == NULL || cerastes_owns_block(g1)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g2);
    if (g1 != NULL) {
      g1->bal = i;
    }
    free(g2);
    i++;
  }
}

// g1 assigned in the loop to g2's block; both handed back as two blocks
void w6b(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_owns(g2) && g1 == NULL && cerastes_owns_block(g2) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1) && cerastes_owns(g2) && cerastes_owns_block(g1) && cerastes_owns_block(g2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g2);
    g1 = g2;
    i++;
  }
}

// g1 may be null; g2's block dropped after the loop (g2 set to null)
void w6c(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_owns(g2) && (g1 == NULL || cerastes_owns_block(g1)) && cerastes_owns_block(g2) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1) && cerastes_owns(g2) && (g1 == NULL || cerastes_owns_block(g1)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g2);
    if (g1 != NULL) {
      g1->bal = i;
    }
    i++;
  }
  g2 = NULL;
}

// control (correct)
void c6a(int n)
    CERASTES_REQUIRES(cerastes_owns(g1) && cerastes_owns(g2) && (g1 == NULL || cerastes_owns_block(g1)) && cerastes_owns_block(g2) && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns(g1) && cerastes_owns(g2) && (g1 == NULL || cerastes_owns_block(g1)) && cerastes_owns_block(g2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(g2);
    if (g1 != NULL) {
      g1->bal = i;
    }
    i++;
  }
}
