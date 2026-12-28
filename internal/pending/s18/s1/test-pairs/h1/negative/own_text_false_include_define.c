// mode: c23, c++20
#include <cerastes.h>
#include "../headers/own_text_configurable.h"

int use(void)
    CERASTES_ENSURES(r, r == 8);

int use(void)
{
  return cap();
}

int main(void)
{
  int k = use();
  return k == 8 ? 0 : 1;
}
