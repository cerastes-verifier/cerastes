#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x);
struct tab { unop t[2]; };
static struct tab o = {{f, NULL}};
static int f(int x) CERASTES_REQUIRES(cerastes_reads(o)) CERASTES_ENSURES(cerastes_reads(o))
{
  if (o.t[0] != NULL) { return o.t[0](x); }
  return x;
}
int main(void) { return f(1); }
