#include <cerastes.h>

struct pt { int x; int y; };

void touch(struct pt *p);

void caller(void)
    CERASTES_ENSURES(true)
{
  struct pt a = {0, 0};
  a.x = 1;
  touch(&a);
  CERASTES_CHECK(a.x == 1);
}
