#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p);

struct S { int v; int* addr() { return &v; } };
void where()
{
  static S s;
  int* g = get();
  s.v = 3;
  *g = 5;
  CERASTES_CHECK(s.v == 3);
  int* p = s.addr();
  give(p);
}
