#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop gt[2];
typedef void wipe_fn(void) CERASTES_REQUIRES(cerastes_owns(gt)) CERASTES_ENSURES(cerastes_owns(gt));
static void wipe(void) CERASTES_REQUIRES(cerastes_owns(gt)) CERASTES_ENSURES(cerastes_owns(gt))
{
  gt[0] = NULL;
}
static int drive(wipe_fn *w) CERASTES_REQUIRES(w != NULL && cerastes_owns(gt)) CERASTES_ENSURES(cerastes_owns(gt))
{
  gt[0] = inc;
  gt[1] = inc;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && gt[0] != NULL)
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    w(); // wrong: may clear gt[0]
    i++;
  }
  return gt[0](1);
}
int main(void) { return drive(wipe); }
