#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct S { char a[4]; char b[4]; };

void row_strcpy(void)
{
  char m[2][4];
  strcpy(m[0], "abc");
}

void member_strcpy(void)
{
  struct S s;
  strcpy(s.a, "abc");
}

void row_pointer_memcpy(void)
{
  char m[2][4];
  char src[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  char *p = m[0];
  memcpy(p, src, 4);
}

void member_memset(void)
{
  struct S s;
  memset(s.a, 0, 4);
}
