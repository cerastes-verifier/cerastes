// Own program (S10 corpus): a constraint violation that the front end only warns about. gcc 16 and Apple clang 21
// reject it; cerastes prints "verified" in C23.
#include <cerastes.h>
int main(void)
{
  int a[] = 1;
  CERASTES_CHECK(a[0] == 1);
  return a[0] - 1;
}
