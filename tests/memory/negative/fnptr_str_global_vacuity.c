// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/fnptr_str_static_init.c
// Pins: vacuity: the state after a call through a global string callback is not contradictory
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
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

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

static int same_len(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1)
{
  (void)b;
  return my_strlen(a) == my_strlen("ab") ? 1 : 0;
}

static compare_fn *table = same_len;

int main(void)
{
  int r = table("abc", "ab");
  CERASTES_CHECK(r <= 1);
  CERASTES_CHECK(false);  // <- here
  (void)r;
  return 0;
}
