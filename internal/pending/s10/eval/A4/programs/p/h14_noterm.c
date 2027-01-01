#include <cerastes.h>
#include <string.h>
#include <stddef.h>

size_t over(void)
{
  char buf[3] = "abc";
  return strlen(buf);
}

int main(void)
{
  return over() == 3 ? 0 : 1;
}
