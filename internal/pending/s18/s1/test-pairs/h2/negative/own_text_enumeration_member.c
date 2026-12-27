// mode: c23
#include "../headers/own_text_enumeration_member.h"

enum e { X = 0, Y = 1, Z = 7 };

int main(void)
{
  struct ops o = {nullptr};
  ops_set(&o);
  o.f(Z);
  return 0;
}
