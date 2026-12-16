// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23, c++20
// twin: tests/memory/own_payload_char.c
// Pins: 0073 "Not built" (home M8: a string payload): a string payload: the owning `char *` member itself is one `char` (a payload, `own_payload_char.c`), but a counted block with a VARIABLE count, `(char *)malloc((unsigned long)n * sizeof(char))`, stored into it is a string: refused at the allocation by the M4.6 character rule, which fires only for a variable count. RESHAPED after Audit P issue 3: the first version used the constant count `8 * sizeof(char)`, which pins the literal-count rule (`a constant allocation size other than sizeof(T)`: M8) instead of the M4.6 rule
// Pre-registered from record 0073 "Not built" (M4.6 then; home M8 since M4.6's Commit R), Audit P issue 3 and the auditor's probe s/s4_counted_char.c (every string route refused at the allocation), one rejection at the variable-count `malloc` (UNSURE: the tag and the line as for the first version: this test was run once and passed with the literal count; the first run of this reshape decides), before any run
#include <cerastes.h>
#include <stdlib.h>

struct lettered {
  CERASTES_OWNING struct lettered *next;
  CERASTES_OWNING char *name;
};

struct lettered *lettered_push(struct lettered *rest, int n)
    CERASTES_REQUIRES((rest == NULL || cerastes_owns_block(rest)) && n > 0 && n < 100)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct lettered *l = (struct lettered *)malloc(sizeof(struct lettered));
  if (l == NULL) {
    abort();
  }
  l->next = rest;
  char *p = (char *)malloc((unsigned long)n * sizeof(char));  // <- here
  if (p == NULL) {
    abort();
  }
  p[0] = 0;
  l->name = p;
  return l;
}
