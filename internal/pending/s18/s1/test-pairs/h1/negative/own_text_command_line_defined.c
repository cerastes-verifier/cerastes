// mode: c23, c++20
// verify-options: '-DH=defined(N)'
#include "../headers/own_text_command.h"

int cap(void)
{
  return 4;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 4);
  return 0;
}
