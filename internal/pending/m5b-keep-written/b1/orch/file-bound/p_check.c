#include <cerastes.h>


int main(void)
{
  char a[sizeof(__FILE__)]; CERASTES_CHECK(sizeof a > 40);
  return 0;
}
