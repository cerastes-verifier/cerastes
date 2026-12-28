// mode: c23, c++20
#include <cerastes.h>
#include "../headers/own_text_dropped.h"

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
