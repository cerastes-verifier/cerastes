#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void must(char *a, char *b)
    CERASTES_REQUIRES(a == b)
    CERASTES_ENSURES(a == b);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  must(&x[0], &x[0]);
  return 0;
}
