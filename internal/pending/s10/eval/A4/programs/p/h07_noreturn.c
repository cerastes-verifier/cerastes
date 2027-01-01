#include <cerastes.h>
#include <stddef.h>

[[noreturn]] void die(int c)
{
  if (c) {
    for (;;) {
    }
  }
}

int main(void)
{
  int *p = NULL;
  die(0);
  return *p;
}
