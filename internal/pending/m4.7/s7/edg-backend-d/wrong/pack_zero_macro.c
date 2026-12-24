#include <cerastes.h>
#pragma pack(1)
#define Z 0
#pragma pack(Z)
struct s { char a; int b; char c; long d; };
int main(void)
{
  unsigned long n = sizeof(struct s);
  CERASTES_CHECK(n == 24);
  return n == 24 ? 0 : 1;
}
