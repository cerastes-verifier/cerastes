// mode: c23, c++20
#define LIMIT 4
#include "../headers/own_text_paste_enum.h"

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
