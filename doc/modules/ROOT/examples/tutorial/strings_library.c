// expect: verified
// expect: native-ok
// mode: c23, c++20
// The functions of <string.h>: strcpy then strlen, memcpy then a read, strcmp through parameters and what its result tells.
// Derived from tests/vlibc/string_strlen_after_strcpy.c, string_memcpy_port.c and string_strcmp_string.c.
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
  CERASTES_CHECK(buffer2[0] == 'H');
}

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}
// end::source[]
