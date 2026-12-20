// probe: Audit M0's pc.c (a bodiless contract reflecting a pointer equality)
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_ENSURES(r, r == (a == b));

int main(void)
{
  char x = 0;
  char y = 0;
  return same(&x, &y) ? 1 : 0;
}
