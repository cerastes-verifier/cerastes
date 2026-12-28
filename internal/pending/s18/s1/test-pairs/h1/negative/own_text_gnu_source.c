// mode: c23
#include "../headers/own_text_path_max.h"

int cap(void)
{
  return 1024;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 1024);
  return 0;
}
