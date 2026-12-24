#include <cerastes.h>
int stderr = 3;
int main()
{
  stderr = 3;
  int v = stderr;
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
