#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct rec { char tag; int v; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  char *p = (char *)malloc(n * sizeof(char));
  if (p == NULL) { return -1; }
  struct rec *s = (struct rec *)malloc(sizeof(struct rec));
  if (s == NULL) { free(p); return -1; }
  s->tag = 'a'; s->v = 1; p[0] = 'a';
  char *r = &s->tag;
  char *t = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 'z';
    *t = 'z';
    i++;
  }
  CERASTES_CHECK(s->tag == 'a' || p[0] == 'a');
  free(s);
  free(p);
  return 0;
}
