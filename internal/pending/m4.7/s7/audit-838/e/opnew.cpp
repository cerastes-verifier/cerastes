#include <cerastes.h>
#include <cstdlib>
void* operator new(std::size_t n)
{
  return std::malloc(n);
}
int main()
{
  return 0;
}
