// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a string initializer produced by the program's own macro (#define MSG "hello"): its whole spelling is quoted text in a verified file, so Part A's item 2 rule and C1's written-literal predicate accept it (question 637)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

#define MSG "hello"
static const char M[] = MSG;

size_t m_len(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(M);
}

int main(void)
{
  size_t a = m_len();
  CERASTES_CHECK(a == 5);
  (void)a;
  return 0;
}
