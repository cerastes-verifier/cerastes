// expect: error permission @ L51
// mode: c23, c++20
// twin: tests/memory/str_result_heap.c
// Pins: record 0078 item 12: the root of the result is a heap buffer that was freed before the length is taken
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: permission at the call; UNSURE: the category, and whether a second error stands at the same line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

char *find(const char *s, char c)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))))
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

void heap_use(void)
{
  char *b = (char *)malloc(3);
  if (b == NULL) {
    return;
  }
  b[0] = 'a';
  b[1] = 'b';
  b[2] = 0;
  const char *p = find(b, 'b');
  if (p != NULL) {
    free(b);
    size_t n = my_strlen(p);  // <- here
    (void)n;
    (void)n;
  } else {
    free(b);
  }
}
