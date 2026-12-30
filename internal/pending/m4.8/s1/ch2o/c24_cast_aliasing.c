// CH2O, p.103 (6.3.4): undefined: (short*)(void*)&x
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int x = 0;
  short *p = (short *)(void *)&x;
  return *p;
}
