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
int unused(void) { struct ent a[2]; a[1].h[0] = cb; return a[1].h[0] != NULL; }
int main(void) { return 0; }
