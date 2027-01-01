#include <cerastes.h>
#include <string.h>
#include <stddef.h>

size_t over(void)
{
  char buf[4] = "abc";
  char *q = buf;
  q[3] = 'x';
  return strlen(buf);
}

int main(void)
{
  return over() == 4 ? 0 : 1;
}
