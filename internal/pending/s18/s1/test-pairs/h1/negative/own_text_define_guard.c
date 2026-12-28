// mode: c23, c++20
#include "../headers/own_text_guarded.h"

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
