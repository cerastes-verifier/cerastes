#include <cerastes.h>

int main(void)
{
  int i = 0;
  int x = 5;
  do {
    i = i + 1;
  } while (x > 3 && 0);
  CERASTES_CHECK(i == 1);
  do {
    i = i + 1;
  } while ((x = 0, 0));
  CERASTES_CHECK(i == 2 && x == 0);
  do {
    i = i + 1;
  } while (0 * x);
  CERASTES_CHECK(i == 3);
  return 0;
}
