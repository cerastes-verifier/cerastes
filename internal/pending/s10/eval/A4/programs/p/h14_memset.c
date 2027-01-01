#include <cerastes.h>
#include <string.h>
#include <stddef.h>

size_t over(void)
{
  char buf[4] = "abc";
  memset(buf, 'a', 4);
  return strlen(buf);
}

int main(void)
{
  return over() == 4 ? 0 : 1;
}
