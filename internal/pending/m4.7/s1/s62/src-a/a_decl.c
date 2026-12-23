// The same through a function this unit only declares, which takes the pointer (record 0076 item 8).
#include <cerastes.h>

int get_hook(void) CERASTES_REQUIRES(true);

void run(int fp, int x)
    CERASTES_REQUIRES(fp != 0);

int g(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
{
  static int n;
  int h = get_hook();
  n = x;
  if (x > 0 && h != 0) {
    run(h, 0);
    CERASTES_CHECK(n == x);
  }
  return 0;
}
