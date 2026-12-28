#include <cerastes.h>


int main(void)
{
  struct s { char a[sizeof(__FILE__)]; }; struct s v; v.a[0] = 1;
  return 0;
}
