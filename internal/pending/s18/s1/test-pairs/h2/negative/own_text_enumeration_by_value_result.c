// mode: c23
#include "../headers/own_text_enumeration_by_value_result.h"

enum e { X = 0, Y = 1, Z = 7 };

enum e mode_get(void)
{
  return Z;
}
