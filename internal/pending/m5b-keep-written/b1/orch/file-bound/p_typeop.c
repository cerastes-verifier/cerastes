#include <cerastes.h>


int main(void)
{
  int n = (int)sizeof(char[sizeof(__FILE__)]); CERASTES_CHECK(n > 0);
  return 0;
}
