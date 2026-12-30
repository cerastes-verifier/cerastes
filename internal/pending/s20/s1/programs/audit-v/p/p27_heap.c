#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
#include <stdlib.h>
int f(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct S *h = (struct S *)malloc(sizeof(struct S));
  if (h == NULL) { abort(); }
  h->n = 0;
  h->a[0] = 4;
  h->a[1] = 5;
  h->a[2] = 6;
  int i = 0;
  LOOP3(i) { h->n = i; i = i + 1; }
  CERASTES_CHECK(s.a[1] == 2);
  free(h);
  return 0;
}
int g(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct P t = {7, 8};
  struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) { abort(); }
  h->x = 0;
  h->y = 9;
  int i = 0;
  LOOP3(i) { s.n = i; t.x = i; i = i + 1; }
  CERASTES_CHECK(s.a[1] == 2);
  CERASTES_CHECK(t.y == 8);
  free(h);
  return 0;
}
int k(void)
{
  struct P t = {7, 8};
  int i = 0;
  LOOP3(i) {
    struct P *h = (struct P *)malloc(sizeof(struct P));
    if (h == NULL) { abort(); }
    h->x = i;
    h->y = t.y;
    t.x = h->x;
    free(h);
    i = i + 1;
  }
  CERASTES_CHECK(t.y == 8);
  return 0;
}
int main(void) { return 0; }
