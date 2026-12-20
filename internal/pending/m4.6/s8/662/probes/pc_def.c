// probe: the declaration with the contract comes first, the body later in the same unit (not a trusted contract)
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

bool same(char *a, char *b)
{
  return a == b;
}
