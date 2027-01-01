#include <cerastes.h>
#include <string.h>
#include <stddef.h>

size_t over(void)
{
  char buf[4] = "abc";
  char src[4] = {'w', 'x', 'y', 'z'};
  memcpy(buf, src, 4);
  return strlen(buf);
}

int main(void)
{
  return over() == 4 ? 0 : 1;
}
