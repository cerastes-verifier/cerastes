// mode: c++20
inline constexpr int N = 4;
#include "../headers/own_text_constexpr.h"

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
