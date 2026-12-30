#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

void where(void)
{
  const char *lit = "ab"; char lc = lit[0]; (void)lc;

  int* g = get();
  int* h = get();
  int* c = g;
  give(c);
  (void)h;
}
