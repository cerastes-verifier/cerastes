#include <cerastes.h>
int stdout = 3;
int main()
{
  stdout = 3;
  int v = stdout;
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
