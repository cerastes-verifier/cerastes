#include <cerastes.h>
struct item { const int id = 1; int n; };
int f(int c) CERASTES_ENSURES(r, r == 0)
{
  if (c) { goto done; }
  struct item v[2];
done:
  return 0;
}
