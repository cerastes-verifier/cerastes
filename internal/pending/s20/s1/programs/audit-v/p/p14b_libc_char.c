#include <cerastes.h>
#include <stddef.h>
#define LOOP3(i) CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i) while (i < 3)
struct P { int x; int y; };
struct S { int a[3]; int n; };
#include <string.h>
struct B { char a[4]; char b[4]; char c; };
int f(void)
{
  char c[4] = {1, 2, 3, 4};
  char d[4] = {4, 5, 6, 7};
  char e[4] = {7, 8, 9, 1};
  struct B s = {{1, 2, 3, 4}, {5, 6, 7, 8}, 9};
  int i = 0;
  LOOP3(i) { memcpy(c, d, 4); memset(s.a, 0, 4); i = i + 1; }
  CERASTES_CHECK(e[1] == 8);
  CERASTES_CHECK(d[1] == 5);
  CERASTES_CHECK(s.b[1] == 6);
  CERASTES_CHECK(s.c == 9);
  return c[0] * 0;
}
int g(void)
{
  char c[4] = {1, 2, 3, 4};
  char d[4] = {4, 5, 6, 7};
  int i = 0;
  LOOP3(i) { memcpy(c, d, 4); i = i + 1; }
  CERASTES_CHECK(c[1] == 2); /* wrong */
  return 0;
}
int main(void) { return 0; }
