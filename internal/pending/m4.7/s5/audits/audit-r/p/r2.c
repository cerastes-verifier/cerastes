#include <cerastes.h>
#include <stddef.h>
#include "r2.h"
unop pick(int k)
{
  (void)k;
  return NULL; // wrong: the header's contract
}
int main(void) { return pick(1)(2); }
