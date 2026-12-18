// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_payload_char.c
// Pins: 0073 "Not built" (home M8: a string payload): a string payload: the owning `char *` member itself is one `char` (a payload, `own_payload_char.c`), but a counted block with a VARIABLE count, `(char *)malloc((unsigned long)n * sizeof(char))`, stored into it is a string: refused at the allocation by the M4.6 character rule, which fires only for a variable count. RESHAPED after Audit P issue 3: the first version used the constant count `8 * sizeof(char)`, which pins the literal-count rule (`a constant allocation size other than sizeof(T)`: M8) instead of the M4.6 rule RE-EXPECTED in M4.6 session 6 (Part H, the owner's answer 647 (a)): Part H builds the counted character block `(char *)malloc((unsigned long)n * sizeof(char))`, so the allocation is no longer refused; the program now fails where an `int` payload does (the `int` twin of this file, edg-backend-h's probe pay_int.c): the store `l->name = p` gives an owner the start of a counted block, `permission` ("owning field `l->name` receives the start of an array: an owner holds one object (an owner of an array: M8)") at the store, one error. The pin of `a string payload is M8` now stands on the owner rows, which name M8; old line: `rejected cerastes-unsupported_expression @ L23`
// Pre-registered from record 0073 "Not built" (M4.6 then; home M8 since M4.6's Commit R), Audit P issue 3 and the auditor's probe s/s4_counted_char.c (every string route refused at the allocation), one rejection at the variable-count `malloc` (UNSURE: the tag and the line as for the first version: this test was run once and passed with the literal count; the first run of this reshape decides), before any run; RE-EXPECTED from its first run on Part H's freeze (frozen/h): `error permission @ L28`, the run printed exactly that one error in both modes (reason in the Pins line, question 160)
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
  char *p = (char *)malloc((unsigned long)n * sizeof(char));
  if (p == NULL) {
    abort();
  }
  p[0] = 0;
  l->name = p;  // <- here
  return l;
}
