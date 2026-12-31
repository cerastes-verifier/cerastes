// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L43
// expect: rejected cerastes-unsupported_annotation @ L58
// expect: rejected cerastes-unsupported_annotation @ L71
// expect: rejected cerastes-unsupported_annotation @ L80
// expect: rejected cerastes-unsupported_annotation @ L89
// expect: rejected cerastes-unsupported_annotation @ L98
// expect: rejected cerastes-unsupported_annotation @ L105
// expect: rejected cerastes-unsupported_annotation @ L114
// mode: c23, c++20
// twin: tests/memory/forall_offset_strlen_older.c
// Pins: record 0086 item 8, question 2243 (c): in every position that item 8 opened, `cerastes_strlen` in an argument of a quantifier, alone or with a constant added or subtracted, is refused at its line.  Every program is right: the string is alive
// Pre-registered from record 0086 items 6 to 8 and question 2243 (c) (test-mutator-1), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool no_a(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 'a';
}

void invariant_right_of_or(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(no_a, s, cerastes_strlen(s)))  // <- here
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  (void)s;
  (void)c;
}

void invariant_arm(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(c > 0 ? cerastes_forall(no_a, s, cerastes_strlen(s) + 0) : 1)  // <- here
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  (void)s;
  (void)c;
}

void invariant_left_of_or(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(cerastes_forall(no_a, s, cerastes_strlen(s)) || c > 0)  // <- here
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    k = k + 1;
  }
  (void)s;
  (void)c;
}

void check_right_of_or(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  CERASTES_CHECK(c > 0 || cerastes_forall(no_a, s, cerastes_strlen(s) - 0));  // <- here
  (void)s;
  (void)c;
}

void check_arm(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  CERASTES_CHECK(c > 0 ? cerastes_forall(no_a, s, cerastes_strlen(s)) : 1);  // <- here
  (void)s;
  (void)c;
}

void check_left_of_or(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  CERASTES_CHECK(cerastes_forall(no_a, s, cerastes_strlen(s)) || c > 0);  // <- here
  (void)s;
  (void)c;
}

void once_invariant(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s))
{
  CERASTES_INVARIANT(cerastes_forall(no_a, s, cerastes_strlen(s)))  // <- here
  do {
  } while (0);
  (void)s;
}

void in_requires(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && (cerastes_forall(no_a, s, cerastes_strlen(s)) || c > 0))  // <- here
    CERASTES_ENSURES(cerastes_string(s))
{
  (void)s;
  (void)c;
}

void in_ensures(const char *s, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_forall(no_a, s, cerastes_strlen(s)))
    CERASTES_ENSURES(cerastes_string(s) && (cerastes_forall(no_a, s, cerastes_strlen(s)) || c > 0))  // <- here
{
  (void)s;
  (void)c;
}
