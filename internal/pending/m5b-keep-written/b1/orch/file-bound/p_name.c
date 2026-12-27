#include <cerastes.h>


int main(void)
{
  char a[sizeof(__FILE_NAME__)]; a[0] = 1;
  return 0;
}
