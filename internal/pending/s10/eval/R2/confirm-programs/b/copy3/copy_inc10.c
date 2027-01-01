#include <cerastes.h>
struct P { int a; };
int main(void)
{
  int x = 0;
  struct P d[2] = {{0}, {0}};
  struct P s[2] = {{10}, {11}};
  d[(int){x++}] = s[x];
  CERASTES_CHECK(d[0].a == 11);
  return 5 / (10 - d[0].a) + 5;
}
