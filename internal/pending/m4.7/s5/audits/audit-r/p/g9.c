#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
struct box { [[cerastes::owning]] struct tab *t; };
void fire(struct box *b) CERASTES_REQUIRES(cerastes_owns(*b)) CERASTES_ENSURES(cerastes_owns(*b));
static int handler(int x) CERASTES_REQUIRES(true);
static int handler(int x)
{
  (void)fire;
  return x;
}
static struct tab keep = {{handler, NULL}};
int main(void) { return 0; }
