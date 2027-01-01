#include <cerastes.h>

int main(int argc, char **argv)
{
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      goto skip;
    }
    int x = 5;
    int *px = &x;
  skip:
    if (x == 5) {
      n = 1;
    } else {
      n = 2;
    }
    i = i + 1;
  }
  return n;
}
