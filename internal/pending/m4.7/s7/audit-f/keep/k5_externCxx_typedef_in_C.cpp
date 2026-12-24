#include <cerastes.h>
extern "C" { extern "C++" { typedef __int128 Div(__int128, __int128); }
static Div __divti3; }
static __int128 __divti3(__int128 a, __int128 b)
{
  return 0;
}
int main()
{
  __int128 y = 3;
  __int128 z = 6 / y;
  CERASTES_CHECK(z == 2);
  return z == 2 ? 0 : 1;
}
