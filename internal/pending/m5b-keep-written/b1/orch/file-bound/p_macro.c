#include <cerastes.h>

#define WHERE __FILE__
int main(void)
{
  char a[sizeof(WHERE)]; a[0] = 1;
  return 0;
}
