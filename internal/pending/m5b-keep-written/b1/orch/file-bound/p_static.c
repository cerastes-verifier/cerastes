#include <cerastes.h>


int main(void)
{
  static char a[sizeof(__FILE__)]; a[0] = 1;
  return 0;
}
