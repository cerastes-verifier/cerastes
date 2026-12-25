// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 and the plan's acceptance: a `strchr`-style function with a `const` parameter returns `(char *)(s + i)`; its contract orders the result against the string across `const`; one caller writes through the result into its own buffer, others read through it in a literal, a frozen array and a `static const` array
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    if (s[i] == c) {
      return (char *)(s + i);
    }
    i++;
  }
  return NULL;
}

void capitalize_own(void)
{
  char word[] = "hello";
  char *p = find(word, 'l');
  if (p != NULL) {
    *p = 'L';
  }
}

int read_literal(void)
{
  char *p = find("abc", 'b');
  if (p == NULL) {
    return 0;
  }
  return *p;
}

int read_frozen(void)
{
  const char w[] = "abc";
  char *p = find(w, 'b');
  if (p == NULL) {
    return 0;
  }
  return *p;
}

static const char K[] = "abc";

int read_static(void)
{
  char *p = find(K, 'c');
  if (p == NULL) {
    return 0;
  }
  return *p;
}
