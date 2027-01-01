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
  long long z = x == 0 ? (long long)e : (long long)(x == 5 ? e : -1);
  int k = (int)(z < 0);
  int d = 1 / (k == 0);
  return d - 1;
}
