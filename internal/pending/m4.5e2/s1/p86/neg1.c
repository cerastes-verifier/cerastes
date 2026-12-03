#include <stddef.h>
#include <stdlib.h>
size_t count_bytes(int n)
{
  return n * sizeof(int);
}
size_t count_bytes2(int n)
{
  return (size_t)n * sizeof(int);
}
size_t big(size_t n)
{
  return n * sizeof(int);
}
