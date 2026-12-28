#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
enum color { red, green };
struct account { const enum color number; int balance; };
void touch(struct account *a) CERASTES_REQUIRES(cerastes_owns(*a)) CERASTES_ENSURES(cerastes_owns(*a) && (unsigned char)(unsigned)a->number == (unsigned char)(unsigned)cerastes_old(a->number));
int main(void)
{
  struct account *a = (struct account *)malloc(sizeof *a);
  if (a == NULL) { return 0; }
  *(enum color *)&a->number = green;
  a->balance = 0;
  touch(a);
  enum color k = a->number;
  CERASTES_CHECK(k == green);
  int r = 0;
  if (k != green) { r = 4; }
  free(a);
  return r;
}
