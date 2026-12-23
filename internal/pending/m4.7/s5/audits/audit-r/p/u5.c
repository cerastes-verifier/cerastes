#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x);
struct tab { unop t[2]; };
static int g(int x)
{
  struct tab a[2] = {{{f, NULL}}, {{NULL, NULL}}};
  struct tab b = a[0];
  return b.t[0](x);
}
static int f(int x) { return g(x); }
int main(void) { return f(1); }
