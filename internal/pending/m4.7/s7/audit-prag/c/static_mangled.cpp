#include <cerastes.h>
extern "C" int _ZL5counti(int again)
  CERASTES_ENSURES(1 == 1);
static int count(int again)
{
  static int n = 0;
  if (again != 0) {
    n = 8;
    return 0;
  }
  n = 7;
  _ZL5counti(1);
  CERASTES_CHECK(n == 7);
  return n;
}
int main() { return count(0) == 7 ? 0 : 1; }
