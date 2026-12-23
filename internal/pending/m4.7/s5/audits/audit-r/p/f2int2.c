#include <cerastes.h>
static const int table[3] = {1, 0, 1};
int main(void)
{
  (void)table[3];
  int a = (table[3], 1);
  return a;
}
