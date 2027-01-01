#include <cerastes.h>

enum E { EA, EB, EC };
enum N { NA = -1, NB };
struct B { enum E f : 3; unsigned u : 3; };

int main(void)
{
  enum E e = EA;
  enum N m = NA;
  int x = -1;
  struct B b = {EA, 0};
  (void)x;
  (void)m;
  (void)b;
  
  int k = (int)((int)m < (int)EA);
  int d = 1 / (k == 1);
  return d - 1;
}
