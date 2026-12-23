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
static hook const ct[2] = {NULL, cb};
int unused(void) { hook p = ct[1]; return p != NULL; }
int main(void) { return 0; }
