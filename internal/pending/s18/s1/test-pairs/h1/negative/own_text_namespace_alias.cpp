// mode: c++20
#include "../headers/own_text_versions.h"
namespace cfg = v2;
#include "../headers/own_text_cfg_contract.h"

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
