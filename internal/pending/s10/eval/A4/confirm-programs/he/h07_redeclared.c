#include <cerastes.h>
#include <stddef.h>

// the attribute stands on a second declaration, and the definition does not repeat it
__attribute__((noreturn)) void die(int c);
void die(int c)
{
  (void)c;
}
int main(void)
{
  int *p = NULL;
  die(0);
  return *p;
}
