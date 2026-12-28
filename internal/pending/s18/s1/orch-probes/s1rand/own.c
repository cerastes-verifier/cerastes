#include <cerastes.h>
enum two { ZERO = 0, ONE = 1 };
void take(unsigned v) CERASTES_REQUIRES(v <= 9U);
void take(enum two v)
{
  CERASTES_CHECK(v == ZERO || v == ONE);
}
int main(void)
{
  take(7U);
  return 0;
}
