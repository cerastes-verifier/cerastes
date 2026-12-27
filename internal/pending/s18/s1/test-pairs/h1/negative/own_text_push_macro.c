// mode: c23, c++20
#include "../headers/own_text_push_base.h"
#include "../headers/own_text_push_pop.h"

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
