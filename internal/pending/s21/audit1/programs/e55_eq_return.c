#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void keepc(const char *x) CERASTES_REQUIRES(cerastes_reads(*x)) { (void)x; }
void keepl(const char *x) CERASTES_REQUIRES(cerastes_reads(*x)) CERASTES_ENSURES(cerastes_live(x)) { (void)x; }
void watchc(const char *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }

int f(void)
{
  const char *a = "abc";
  const char *b = "abc";
  int t = b[0];
  watchc(a);
  return t - t;
}
int main(void) { return f(); }
