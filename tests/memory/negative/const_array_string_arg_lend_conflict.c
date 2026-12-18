// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/const_array_string_arg.c
// Pins: M8: a callee that holds K (it calls first(), which reads S at a variable index) receives a pointer rooted at S as a string: the caller cannot both lend a share and hold the group the callee's requires takes, so the call fails with a mapped permission row at the call (the same program with a callee that does not name K is const_array_string_arg.c)
// Pre-registered from record 0075 item 11 (c) (record 0075's mapped failing row; part-c2-vir.md 2.10) (Part C2), before any run: permission at the marked line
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

static const char S[] = "abc";

char first(size_t k)
    CERASTES_REQUIRES(k < 4)
{
  return S[k];
}

size_t holder_len(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  char c = first(0);
  (void)c;
  return my_strlen(s);
}

int main(void)
{
  size_t n = holder_len(S);  // <- here
  (void)n;
  return 0;
}
