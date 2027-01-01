#include <cerastes.h>
#include <string.h>
#include <stddef.h>

size_t cut(void)
{
  char buf[4];
  strncpy(buf, "abcdefgh", 4);
  return strlen(buf);
}

int main(void)
{
  return cut() == 4 ? 0 : 1;
}
