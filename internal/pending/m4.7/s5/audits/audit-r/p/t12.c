#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
void fire(struct tab s) CERASTES_ENSURES(true);
static int handler(int x)
{
  struct tab o = {{NULL, NULL}};
  o.f[1] = handler;
  fire(o);
  return x;
}
int main(void) { return handler(1); }
