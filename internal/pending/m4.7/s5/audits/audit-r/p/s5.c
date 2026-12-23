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
static hook m[2][2] = {{NULL, NULL}, {NULL, cb}};
int main(void) { return 0; }
