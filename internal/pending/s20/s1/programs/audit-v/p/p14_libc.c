#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
#include <string.h>
#include <stdlib.h>
int f(void)
{
  struct S s = {{1, 2, 3}, 5};
  struct S t = {{4, 5, 6}, 7};
  struct S u = {{7, 8, 9}, 1};
  int i = 0;
  LOOP3(i) { memcpy(&s, &t, sizeof(struct S)); i = i + 1; }
  CERASTES_CHECK(u.a[1] == 8 && u.n == 1);
  return s.n * 0;
}
int g(void)
{
  int c[3] = {1, 2, 3};
  int d[3] = {4, 5, 6};
  struct S u = {{7, 8, 9}, 1};
  int i = 0;
  LOOP3(i) { memcpy(c, d, sizeof(c)); memset(u.a, 0, sizeof(u.a)); i = i + 1; }
  CERASTES_CHECK(u.n == 1);
  CERASTES_CHECK(d[1] == 5);
  return c[0] * 0;
}
int h(void)
{
  struct S u = {{7, 8, 9}, 1};
  int i = 0;
  LOOP3(i) {
    int *q = (int *)malloc(sizeof(int));
    if (q == NULL) { abort(); }
    *q = i;
    free(q);
    i = i + 1;
  }
  CERASTES_CHECK(u.n == 1);
  return 0;
}
int main(void) { return f() + g() + h(); }
