#include <cerastes.h>

bool le(char *p)
    CERASTES_ENSURES(r, r == (p <= cerastes::old(p)));

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char c = 0; bool s = le(&c);
  if (s) {
    return 1;
  }
  return 0;
}
