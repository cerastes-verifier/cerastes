#include <cerastes.h>
#include <stdlib.h>
enum neg { A = -1, B = 0 };
enum neg rand(void);

int main(void)
{
  enum neg r = rand();
  CERASTES_CHECK(r <= 0);
  return 0;
}
