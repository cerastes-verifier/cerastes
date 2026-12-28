// mode: c23, c++20
#define N 4
#define OWN_TEXT_HEADER "../headers/own_text_value.h"
#include OWN_TEXT_HEADER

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
