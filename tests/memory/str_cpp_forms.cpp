// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 items 3 and 4: the C++ spellings cerastes::string, cerastes::owns_string and cerastes::strlen (part-b-encoder.md section 1): strlen under the read atom, an owned writer, and a caller that uses both
// Pre-registered from record 0075 item 3 and 4 (Part B), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes::string(s))
    CERASTES_ENSURES(r, cerastes::string(s) && r == cerastes::strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes::strlen(s))
  CERASTES_DECREASES(cerastes::strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

void upcase_first(char *s)
    CERASTES_REQUIRES(cerastes::owns_string(s))
    CERASTES_ENSURES(cerastes::owns_string(s))
{
  size_t n = my_strlen(s);
  if (0 < n && 'a' <= s[0] && s[0] <= 'z') {
    s[0] = s[0] - 32;
  }
}

size_t use_cpp(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = "abc";
  upcase_first(buf);
  return my_strlen(buf);
}
