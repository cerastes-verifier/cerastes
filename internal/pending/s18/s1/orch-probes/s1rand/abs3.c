#include <cerastes.h>
#include <stdlib.h>
enum neg { A = -1, B = 0 };
enum neg abs(int x);

int main(void)
{
  (void)abs(-3);
  CERASTES_CHECK(false);
  return 0;
}
