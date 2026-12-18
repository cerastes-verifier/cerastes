// expect: error permission @ L11
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_ptr_local_init.c
// Pins: `*"abc" = c`: record 0075 item 10 (j): a store whose address is a literal's indirection is refused with the text "writes to a string literal" (not the generic "as a value at this place" text of frozen/c1, which listed an indirection's base as accepted: Audit C1 should-fix 4, d/w10.c, d/w2.c). The harness checks the tag and line only; the text is checked by rejtexts.py. CORRECTED under question 160 (first run on frozen/c1b, test-mutator-c4's report 2; the file was lit_reject_store_deref_literal_c.c): pre-registered `rejected cerastes-unsupported_expression` (UNCERTAIN: frozen/c1's tag and line), the run reports `permission` at the store with the text "writes to a string literal: no program may write one (record 0075 item 8)": the same text as the subscript form, a verification error not a refusal
// Pre-registered from record 0075 item 10 (j) (Audit C1's d/w10.c) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line; now error permission at the marked line
#include <cerastes.h>
#include <stddef.h>
void put(char c)
{
  *"abc" = c;  // <- here
}
