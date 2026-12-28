#include <cerastes.h>
#include <stdlib.h>
struct account { const int number; int balance; };
void touch(struct account *a) CERASTES_REQUIRES(cerastes_owns(*a)) CERASTES_ENSURES(cerastes_owns(*a));
int main(void)
{
  struct account *a = (struct account *)calloc(1, sizeof *a);
  if (a == NULL) { return 0; }
  touch(a);
  int k = a->number;
  CERASTES_CHECK(k == 0);
  free(a);
  return k;
}
