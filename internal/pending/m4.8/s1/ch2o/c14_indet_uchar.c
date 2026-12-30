// CH2O, p.34 (2.6.1): undefined in CH2O: a use of an indeterminate unsigned char
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  unsigned char i;
  &i;
  return i + 0;
}
