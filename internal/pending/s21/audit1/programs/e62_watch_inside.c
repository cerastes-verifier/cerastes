#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void keepc(const char *x) CERASTES_REQUIRES(cerastes_reads(*x)) { (void)x; }
void watchc(const char *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }
void watchi(const int *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }
static const char K2[] = "abc";
static const char K3[] = "abc";
struct S { int x; int y; };
static const struct S C = {1, 2};

int main(void)
{
  int i = 0; int t = 0;
  t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = K2[0]; t = "abc"[1]; watchc(&K2[0]); i++; }
  return t - t;
}
