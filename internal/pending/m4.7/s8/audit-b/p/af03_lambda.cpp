#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p);

void where()
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  auto l = []() { return &s; };
  give(l());
}
