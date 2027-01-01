#include <cerastes.h>

int main(int argc, char **argv)
{
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int x;
    if (i == 0) {
      x = 5;
      i = i + 1;
      continue;
    }
    if (x == 5) {
      n = 1;
    }
    i = i + 1;
  }
  return n;
}
