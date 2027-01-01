// H12: two members of a union are one object
#include <cerastes.h>
union U { int a; int b; };
int main(void)
{
  union U u;
  u.a = 1;
  int r = (u.a = 2) + u.b;
  return r - 4;
}
