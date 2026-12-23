#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef void (*hook)(void);
void fire(void) CERASTES_ENSURES(true);
static void cb(void)
{
  static int n = 0;
  n = 1;
  fire();
  CERASTES_CHECK(n == 1); // wrong: fire may call cb
  if (n > 1) { n = 0; }
}
struct ent { int k; hook h[1]; };
static const struct ent *unusedp;
static struct ent ga[2] = {{1, {NULL}}, {2, {cb}}};
int main(void) { return 0; }
