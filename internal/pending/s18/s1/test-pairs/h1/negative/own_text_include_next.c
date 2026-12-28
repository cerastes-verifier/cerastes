// mode: c23, c++20
#define N 4
#include_next "../headers/own_text_value.h"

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
