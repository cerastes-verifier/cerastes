#include <cerastes.h>
__int128 __divti3(__int128 a, __int128 b)
{
  (void)a;
  (void)b;
  return 0;
}
int main(int argc, char** argv)
{
  (void)argv;
  __int128 x = 6;
  __int128 y = argc > 0 ? 2 : 3;
  __int128 q = x / y;
  CERASTES_CHECK(q == 3 || q == 2);
  return q == 3 || q == 2 ? 0 : 1;
}
