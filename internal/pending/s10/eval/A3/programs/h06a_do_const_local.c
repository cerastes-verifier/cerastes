#include <cerastes.h>

int main(void)
{
  const int z = 0;
  int i = 0;
  do {
    i = i + 1;
  } while (z);
  CERASTES_CHECK(i == 1);
  return 0;
}
