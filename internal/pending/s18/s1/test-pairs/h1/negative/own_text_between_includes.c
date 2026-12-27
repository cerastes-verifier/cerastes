// mode: c23, c++20
#include "../headers/own_text_push_base.h"
typedef long T;
#include "../headers/own_text_between.h"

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
