// mode: c++20
#include <cerastes.h>
#include "../headers/own_text_versions.h"
namespace v2 {
#include "../headers/own_text_wrap_contract.h"
}

extern "C" int cap(void)
{
  return 4;
}

int main()
{
  [[maybe_unused]] int v = v2::cap();
  CERASTES_CHECK(v == 4);
  return 0;
}
