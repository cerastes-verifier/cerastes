#include <cerastes.h>
int environ = 3;
int main()
{
  environ = 3;
  int v = environ;
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
