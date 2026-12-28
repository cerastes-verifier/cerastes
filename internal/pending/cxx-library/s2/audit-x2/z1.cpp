#include <cerastes.h>
#include <cstdlib>
#include <string>
#include <err.h>
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int f(int err)
    CERASTES_ENSURES(r, r >= err)
{
  return MAX(err, 0);
}
