// mode: c23, c++20
struct s { int a; int b; };
#include "../headers/own_text_struct.h"

int cap(void)
{
  return 8;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 8);
  return 0;
}
