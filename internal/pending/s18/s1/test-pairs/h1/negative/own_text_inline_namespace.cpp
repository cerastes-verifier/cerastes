// mode: c++20
namespace lib { inline namespace v2 {} }
#include "../headers/own_text_lib.h"
#include "../headers/own_text_lib_contract.h"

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
