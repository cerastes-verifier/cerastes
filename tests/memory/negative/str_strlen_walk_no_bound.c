// expect: error permission @ L19
// expect: error null-dereference @ L19
// mode: c23, c++20
// twin: tests/memory/str_strlen_walk.c
// Pins: 0075 items 4 and 5, 0065 item 13 (a dropped invariant conjunct): the invariant has no q == s + i, so the pointer's place is unknown after the first iteration: the read of *q has no permission (S61: insufficient permission to access v_q); the null-dereference row at the same read has the same cause
// Pre-registered from record 0075 item 4 and 5 (Part B), before any run: permission at the marked line
// Pre-run correction (first run, question 160): the program and the expects: the first form (invariant i <= strlen(s), result r == strlen(s)) also reported invariant-preserved at the invariant and a postcondition error, cascades of the same missing conjunct; the loop is bounded by a parameter n now (invariant i <= n, kept by the guard i < n), so the one cause shows only at the read, as two rows (permission, null-dereference)
#include <cerastes.h>
#include <stddef.h>

size_t walk(const char *s, size_t n)
    CERASTES_REQUIRES(cerastes_string(s) && n <= 100)
    CERASTES_ENSURES(r, cerastes_string(s) && r <= n)
{
  const char *q = s;
  size_t i = 0;
  CERASTES_INVARIANT(i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n && *q != 0) {  // <- here
    q++;
    i++;
  }
  return i;
}
