#include "common.h"

int f(struct node *n, int k)
    CERASTES_REQUIRES(cerastes_reads(*n))
    CERASTES_ENSURES(r, cerastes_reads(*n))
{
  static int s = 1;
  const char *t = "a";
  (void)t;
  CERASTES_GHOST(int g = k);
  if (k > 3) {
    goto done;
  }
  switch (n->value % 3) {
  case 0:
    return s;
  default:
    switch (n->value) {
    case 1:
      break;
    default:
      break;
    }
  }
done:
  do {
    switch (n->value) {
    default:
      break;
    }
  } while (0);
  return 0;
}
