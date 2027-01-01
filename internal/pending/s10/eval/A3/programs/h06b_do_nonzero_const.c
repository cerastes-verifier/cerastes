#include <cerastes.h>

enum { GO = 1 };

int main(void)
{
  int i = 0;
  do {
    i = i + 1;
    if (i == 3) {
      break;
    }
  } while (GO - 1 + (sizeof(int) == sizeof(int)));
  CERASTES_CHECK(i == 1);
  return 0;
}
