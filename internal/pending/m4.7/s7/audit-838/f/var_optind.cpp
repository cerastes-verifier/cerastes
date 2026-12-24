#include <cerastes.h>
int optind = 3;
int main()
{
  optind = 3;
  int v = optind;
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
