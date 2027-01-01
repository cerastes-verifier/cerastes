#include <cerastes.h>

int main(int argc, char **argv)
{
  int n = 0;
  if (argc > 0) {
    goto skip;
  }
  int x = 5;
skip:
  if (x == 5) {
    n = 1;
  } else {
    n = 2;
  }
  return n;
}
