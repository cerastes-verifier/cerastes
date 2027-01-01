#include <cerastes.h>
#include <stdlib.h>
struct W { char *s; };
int is_one(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_string(h->s) && cerastes_strlen(h->s) == 1)
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_string(h->s) && r == 1)
{
  return h->s[1] == 0;
}
int main(void)
{
  int a[2] = {0, 0};
  char *s = (char *)malloc(2);
  if (s == NULL) {
    return 0;
  }
  s[0] = 1;
  s[1] = 0;
  struct W h = {s};
  a[is_one(&h)] = (free(s), 7);
  return a[0] + a[1] - 7;
}
