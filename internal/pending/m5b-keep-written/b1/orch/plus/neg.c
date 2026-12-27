#include <cerastes.h>
enum color { RED, GREEN, BLUE };
enum neg { NA = -1, NB };
int f(enum color c)
    CERASTES_REQUIRES(c == GREEN)
    CERASTES_ENSURES(r, r == 0)
{
  return c == +NA;
}
