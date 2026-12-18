// expect: error postcondition @ L27
// mode: c23, c++20
// twin: tests/memory/const_array_global_string_macro.c
// Pins: the macro's literal has five characters: the length claimed to be 4 fails the postcondition
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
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
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(M);  // <- here
}

int main(void)
{
  size_t a = m_len();
  (void)a;
  return 0;
}
