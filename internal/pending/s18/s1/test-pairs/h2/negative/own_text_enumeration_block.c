// mode: c23
#include <stdlib.h>
#include "../headers/own_text_enumeration_block.h"

enum e { X = 0, Y = 1, Z = 7 };

int main(void)
{
  enum e *p = (enum e *)malloc(sizeof(enum e));
  if (p == NULL)
  {
    return 0;
  }
  *p = Z;
  mode_put(p);
  return 0;
}
