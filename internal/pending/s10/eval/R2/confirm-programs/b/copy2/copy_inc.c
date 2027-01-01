#include <cerastes.h>
struct P { int a; };
int main(void)
{
  int x = 0;
  struct P d[2] = {{0}, {0}};
  struct P s[2] = {{10}, {11}};
  d[(int){x++}] = s[x];
  return 5 / (11 - d[0].a) - 5;
}
