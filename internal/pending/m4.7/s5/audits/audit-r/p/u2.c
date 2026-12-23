#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x);
static unop m[2][2] = {{NULL, f}, {NULL}};
static int f(int x) CERASTES_REQUIRES(cerastes_reads(m)) CERASTES_ENSURES(cerastes_reads(m))
{
  if (m[0][1] != NULL) { return m[0][1](x); }
  return x;
}
int main(void) { return f(1); }
