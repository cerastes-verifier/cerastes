#include <cerastes.h>
#include <string.h>
#include <stddef.h>

size_t cut(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4];
  strncpy(buf, "abc", 4);
  return strlen(buf);
}

int main(void)
{
  return cut() == 3 ? 0 : 1;
}
