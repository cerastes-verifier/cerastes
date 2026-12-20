#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void direct_memcpy(void)
{
  char a[8] = "abc";
  char b[8];
  __builtin___memcpy_chk(b, a, 8, __builtin_object_size(b, 0));
}

void direct_memset(void)
{
  char b[8];
  __builtin___memset_chk(b, 0, 8, __builtin_object_size(b, 0));
}

void direct_strcpy(void)
{
  char b[8];
  __builtin___strcpy_chk(b, "abc", __builtin_object_size(b, 1));
}
