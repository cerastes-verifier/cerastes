#include <string>
#include <cerastes.h>
int* f()
    CERASTES_ENSURES(r, r == nullptr)
{
  return (int*)(sizeof(std::string) - 24);
}
