#include <cerastes.h>
#include <stdlib.h>
enum two { ZERO = 0, ONE = 1 };
enum two abs(int x);

int main(void)
{
  enum two r = abs(-3);
  CERASTES_CHECK(r <= 1);
  return 0;
}
