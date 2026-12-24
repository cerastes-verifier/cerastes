#include <cerastes.h>
typedef __int128 Div(__int128, __int128);
extern "C" { static inline Div __divti3; }
static inline __int128 __divti3(__int128 a, __int128 b)
{
  return 0;
}
int main()
{
  __int128 u = __divti3(1, 1);
  __int128 y = 3;
  __int128 z = 6 / y;
  CERASTES_CHECK(z == 2);
  return z == 2 && u == 0 ? 0 : 1;
}
