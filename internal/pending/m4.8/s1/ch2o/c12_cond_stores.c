// CH2O, p.33 (2.5.9): defined: a sequence point after the condition of ?:
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int x = 0;
  int y = ((x = 3) ? (x = 4) : (x = 5));
  CERASTES_CHECK(y == 4);
  CERASTES_CHECK(x == 4);
  return 0;
}
