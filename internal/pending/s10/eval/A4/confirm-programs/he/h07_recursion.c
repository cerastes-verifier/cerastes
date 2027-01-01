#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

// two functions that say they do not return and only call each other
[[noreturn]] void ping(int c);
[[noreturn]] void pong(int c)
{
  ping(c);
}
[[noreturn]] void ping(int c)
{
  pong(c);
}
int main(void)
{
  int *p = NULL;
  ping(0);
  return *p;
}
