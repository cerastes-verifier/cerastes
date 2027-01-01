#include <cerastes.h>
struct S { int v; };
struct P { int a; };
int main()
{
  int x = 0;
  P d[2] = {{0}, {0}};
  P s[2] = {{10}, {11}};
  d[S{x++}.v] = s[x];
  CERASTES_CHECK(d[0].a == 11);
  return 5 / (10 - d[0].a) + 5;
}
