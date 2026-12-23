#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
void fire(unop (*m)[2]) CERASTES_REQUIRES(cerastes_reads_range(m, 2)) CERASTES_ENSURES(cerastes_reads_range(m, 2));
static int handler(int x)
{
  unop m[2][2] = {{NULL, NULL}, {NULL, NULL}};
  m[1][0] = handler;
  fire(m);
  return x;
}
int main(void) { return handler(1); }
