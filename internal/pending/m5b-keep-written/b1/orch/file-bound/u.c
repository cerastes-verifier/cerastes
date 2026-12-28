#include <cerastes.h>

int main(void)
{
  char a[sizeof(__FILE__)];
  a[40] = 1;
  return a[40] - 1;
}
