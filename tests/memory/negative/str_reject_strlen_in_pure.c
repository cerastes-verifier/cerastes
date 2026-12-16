// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (T4, tag unsupported_annotation: the existing text of the pure function's body, home M8): cerastes_strlen in the body of a pure function
// Pre-registered from record 0075 item 4 (Part B), before any run: rejected cerastes-unsupported_annotation at the marked line
// Pre-run correction (edg-backend-b3 report 1, question 160): the file held no function with a body, so the pure function's body was never read ("nothing to verify"); a user function that uses it in a requires is added after it (the marked line moves from L11 to L12 with the added header line)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool short_at(size_t k, const char *s, size_t n)
{
  return !(k < n) || s[k] != 0 || cerastes_strlen(s) == n;  // <- here
}

size_t short_at_user(const char *s, size_t n)
    CERASTES_REQUIRES(n <= 100 && cerastes_reads_range(s, n) && short_at(0, s, n))
{
  (void)s;
  return n;
}
