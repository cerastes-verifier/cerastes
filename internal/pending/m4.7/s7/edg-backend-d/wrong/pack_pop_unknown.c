#include <cerastes.h>
#pragma pack(push, 1)
#pragma pack(pop, nothere)
struct s { char a; int b; char c; long d; };
int main(void)
{
  unsigned long n = sizeof(struct s);
  CERASTES_CHECK(n == 24);
  return n == 24 ? 0 : 1;
}
