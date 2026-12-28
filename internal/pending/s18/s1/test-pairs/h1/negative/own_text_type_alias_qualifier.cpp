// mode: c++20
#include "../headers/own_text_traits.h"
using cfg = v2::kinds;
#include "../headers/own_text_kind_contract.h"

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
