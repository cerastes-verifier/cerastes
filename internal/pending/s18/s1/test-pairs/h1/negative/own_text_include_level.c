// mode: c23, c++20
#include "../headers/own_text_level_wrapper.h"

int cap(void)
{
  return 2;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 2);
  return 0;
}
