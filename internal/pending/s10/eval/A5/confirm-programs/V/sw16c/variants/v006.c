#include <cerastes.h>

enum E { EA, EB, EC };
enum N { NA = -1, NB };

int main(void)
{
  enum E e = EA;
  enum N m = NA;
  int x = -1;
  (void)x;
  (void)m;
  
  int k = (int)((int)m < (int)EA);
  int d = 1 / (k == 1);
  return d - 1;
}
