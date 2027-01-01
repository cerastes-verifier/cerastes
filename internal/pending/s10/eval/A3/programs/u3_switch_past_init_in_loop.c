#include <cerastes.h>

int main(int argc, char **argv)
{
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    switch (i) {
    case 0:;
      int x = 5;
      n = x;
      break;
    default:
      if (x == 5) {
        n = 1;
      } else {
        n = 2;
      }
      break;
    }
    i = i + 1;
  }
  return n;
}
