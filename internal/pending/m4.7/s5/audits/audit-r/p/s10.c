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
int unused(hook *t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && (r == 0 || t[0] == cb)) { return t[0] == cb; }
int main(void) { return 0; }
