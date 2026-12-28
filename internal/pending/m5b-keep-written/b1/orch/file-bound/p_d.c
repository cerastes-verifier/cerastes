#include <cerastes.h>


int main(void)
{
  char a[sizeof(__DATE__)]; a[11] = 1;
  return 0;
}
