// mode: c23
#include "../headers/own_text_enumeration_range.h"

enum e { X = 0, Y = 1, Z = 7 };

int main(void)
{
  enum e v[1] = {Z};
  mode_first(v, 1);
  return 0;
}
