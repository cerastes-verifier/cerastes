#include <cerastes.h>
static int g = 0;
void _exit(int x)
{
  (void)x;
  ++g;
}
int main(void)
{
  int v = 0;
  _exit(3);
  CERASTES_CHECK(v == 1);
  return v == 1 ? 0 : 1;
}
