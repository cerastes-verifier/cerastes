// A5 H16: an enumeration value outside the range of its enumerators: valid C, undefined in C++ (no fixed underlying type)
#include <cerastes.h>

enum E { EA, EB };

int load(enum E e)
    CERASTES_ENSURES(r, r == (int)e)
{
  return (int)e;
}

int main(void)
{
  int x = 7;
  (void)x;
  enum E e = (enum E)(EB + 1);
  int y = load(e);
  return y == 0 ? 1 : 0;
}
