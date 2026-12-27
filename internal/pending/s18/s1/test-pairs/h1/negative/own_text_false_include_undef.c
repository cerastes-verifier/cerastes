// mode: c23, c++20
#include <cerastes.h>
#include "../headers/own_text_push_base.h"
#include "../headers/own_text_ifdef.h"

int use(void)
    CERASTES_ENSURES(r, r == 3);

int use(void)
{
  return cap();
}

int main(void)
{
  int k = use();
  return k == 3 ? 0 : 1;
}
