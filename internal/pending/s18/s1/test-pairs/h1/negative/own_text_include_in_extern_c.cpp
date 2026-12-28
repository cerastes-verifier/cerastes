// mode: c++20
#include <cerastes.h>
#include "../headers/own_text_plain_contract.h"

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
