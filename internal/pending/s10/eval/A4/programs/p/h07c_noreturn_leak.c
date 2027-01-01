#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

[[noreturn]] void die(int c)
{
  int *p = (int *)malloc(sizeof(int));
  if (c) {
    exit(1);
  }
  (void)p;
}

int main(void)
{
  int *p = NULL;
  die(0);
  return *p;
}
