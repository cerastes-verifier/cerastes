#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
int main(void)
{
  unop t[] = {inc, inc};
  unop u[2] = {inc, inc, };
  unop w[2] = {{inc}, {inc}};
  unop v[2] = {[0 ... 1] = inc};
  return t[1](1) + u[1](1) + w[1](1) + v[1](1);
}
