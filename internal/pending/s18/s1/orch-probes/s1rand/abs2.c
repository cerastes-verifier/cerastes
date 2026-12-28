#include <cerastes.h>
#include <stdlib.h>
enum neg { A = -1, B = 0 };
enum neg abs(int x);

int main(void)
{
  enum neg r = abs(-3);
  CERASTES_CHECK(r != A);
  CERASTES_CHECK(r == B);
  return 0;
}
