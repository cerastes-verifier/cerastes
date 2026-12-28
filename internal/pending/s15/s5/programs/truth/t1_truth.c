#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
struct account { const int number; int balance; };
void touch(struct account *a) CERASTES_REQUIRES(cerastes_owns(*a)) CERASTES_ENSURES(cerastes_owns(*a) && (bool)a->number == (bool)cerastes_old(a->number));
int main(void)
{
  struct account *a = (struct account *)malloc(sizeof *a);
  if (a == NULL) { return 0; }
  *(int *)&a->number = 1;
  a->balance = 0;
  touch(a);
  int k = a->number;
  CERASTES_CHECK(k == 1);
  free(a);
  return k - 1;
}
