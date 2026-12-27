// mode: c23
#include "../headers/own_text_open_brace.h"
 + 3;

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
