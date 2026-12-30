// CH2O, p.26 (2.5.2): defined: unsigned char may copy padding
#include <cerastes.h>
#include <stdlib.h>

struct S {
  short x;
  short *r;
};

int main(void)
{
  struct S s1 = {10, NULL};
  s1.r = &s1.x;
  struct S s2;
  for (int i = 0; i < (int)sizeof(struct S); i++) {
    ((unsigned char *)&s2)[i] = ((unsigned char *)&s1)[i];
  }
  return s2.x;
}
