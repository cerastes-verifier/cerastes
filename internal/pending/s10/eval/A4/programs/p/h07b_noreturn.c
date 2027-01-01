#include <cerastes.h>
#include <stddef.h>

[[noreturn]] void die(int c)
{
  (void)c;
}

int main(void)
{
  int *p = NULL;
  die(0);
  return *p;
}
