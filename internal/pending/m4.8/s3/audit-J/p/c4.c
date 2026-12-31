#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct arr { const int t[2]; int y; };
struct h { struct arr *peek; int g; };
void f(struct h *o) CERASTES_REQUIRES(cerastes_owns(*o) && o->peek != NULL && o->g == 1) CERASTES_ENSURES(cerastes_owns(*o))
{
  struct h *w = o;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w->g == 0 || cerastes_owns(*w->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
