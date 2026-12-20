// expect: verified
// expect: native-ok
// mode: c23, c++20
// A call of each of strlen, strcpy, memcpy, memcmp, strcmp and memset, with what is known after it.
// Derived from tests/vlibc/string_strlen_after_strcpy.c, string_memcpy_port.c, string_memcmp_sites.c, string_strcmp_string.c and string_memset_sites.c.
// tag::source[]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

size_t copied_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  char src[4] = "abc";
  char dst[4];
  strcpy(dst, src);
  return strlen(dst);
}

void copy_bytes(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[7];
  memcpy(buffer2, buffer1, 7);
  CERASTES_CHECK(buffer2[5] == '!');
  CERASTES_CHECK(buffer2[6] == 0);
}

void compare_bytes(void)
{
  char a[2] = {1, 2};
  char b[2] = {1, 3};
  int r = memcmp(a, b, 2);
  CERASTES_CHECK(r != 0);
  (void)r;
}

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

char local_fill(void)
    CERASTES_ENSURES(r, r == 'x')
{
  char a[4];
  memset(a, 'x', 4);
  return a[3];
}
// end::source[]
