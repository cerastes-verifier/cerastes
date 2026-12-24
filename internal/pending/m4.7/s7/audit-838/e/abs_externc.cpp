#include <cerastes.h>
extern "C" int toupper(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int main()
{
  int v = toupper(97);
  CERASTES_CHECK(v == 97);
  return v == 97 ? 0 : 1;
}
