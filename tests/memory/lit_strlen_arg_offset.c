// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer into a literal at a constant offset as a string argument (the interim pin str_reject_arg_literal_offset.c, retired with C1, owner answer 635), spelled &"abc"[n]: length 2 at 1, 1 at 2, 0 at 3 (the terminator alone). The spelling "abc" + n (the record's) cannot be a positive: clang's -Wstring-plus-int refuses it under the native -Werror and a native-ok test may not switch it off, so that spelling is pinned by the twins lit_strlen_arg_offset_wrong_len.c and _wrong_tail.c (they must fail at their check, not be rejected); UNCERTAIN whether the design identifies &"abc"[n] (a ck_address over a subscript) as well as "abc" + n
// Pre-registered from record 0075 items 6 (i), 8 and 10 (Part C1), before any run: verifies in both modes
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

size_t tail1(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(&"abc"[1]);
}

size_t tail2(void)
    CERASTES_ENSURES(r, r == 1)
{
  return my_strlen(&"abc"[2]);
}

size_t tail3(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen(&"abc"[3]);
}

size_t whole(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(&"abc"[0]);
}

size_t long_tail(void)
    CERASTES_ENSURES(r, r == 8)
{
  return my_strlen(&"Hello, world!"[5]);
}
