// mode: c23, c++20
#include "../headers/own_text_limit.h"
#include "../headers/own_text_limit_contract.h"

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
