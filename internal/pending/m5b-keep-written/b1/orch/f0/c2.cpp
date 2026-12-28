#include <string>
#include <cerastes.h>
int g = 1;
int h = 2;
static int* p = (sizeof(std::string) == 24) ? &g : &h;
int main()
{
  CERASTES_CHECK(p == &g);
  return 0;
}
