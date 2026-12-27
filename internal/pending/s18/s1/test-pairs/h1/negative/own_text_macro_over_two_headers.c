// mode: c23, c++20
#include "../headers/own_text_open_first.h"
4
#include "../headers/own_text_close_second.h"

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
