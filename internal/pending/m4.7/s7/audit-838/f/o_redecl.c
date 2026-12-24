#include <cerastes.h>
#include <stddef.h>
extern void* memmove(void* d, const void* s, size_t n);
int puts(const char* s);
size_t strlen(const char* s);
int index(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int main(void)
{
  int v = index(3);
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
