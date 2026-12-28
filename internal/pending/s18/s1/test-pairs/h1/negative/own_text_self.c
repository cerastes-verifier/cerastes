// mode: c23, c++20
#include "../headers/own_text_self.h"
#define N 4

#ifdef OWN_TEXT_SELF_DONE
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
#endif
