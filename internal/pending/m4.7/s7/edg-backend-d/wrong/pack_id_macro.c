#include <cerastes.h>
#define id 4
#pragma pack(push, id, 1)
struct s { char a; int b; char c; long d; };
int main(void)
{
  unsigned long n = sizeof(struct s);
  CERASTES_CHECK(n == 24);
  return n == 24 ? 0 : 1;
}
