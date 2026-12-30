// CH2O, p.27 (2.5.3): defined, the value is unspecified: a member store writes the padding
#include <cerastes.h>
#include <stdlib.h>

struct S {
  char x;
  char y;
  char z;
};

int main(void)
{
  struct S s = {1, 1, 1};
  ((unsigned char *)&s)[3] = 10;
  s.x = 0;
  s.y = 0;
  s.z = 0;
  return ((unsigned char *)&s)[3];
}
