// expect: error conversion @ L21
// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/pred_seq_getter_char.c
// Pins: 0074 item 4 (`unsigned char` elements built from an `int` field): the getter's `_of(unsigned char, n->value)` takes an `int` cell, so its `conversion` row fails, and the element stays in the sequence, so the getter's implied `ensures` breaks its range too (Part A's `seq_of_out_of_range.c`'s two errors at one line); `cnodes_cons` takes an `int` value that the program does not state in range, its `_of` row failing too; the marked line carries the getter's two errors
// Pre-registered from record 0074 (Part B), before any run: two errors at the getter's `return` line: `conversion`, `postcondition` (UNSURE: `cnodes_cons` is a third and fourth error at its own `ensures` line, so its parameter keeps the type `unsigned char` here) ; revised before any run (test-mutator report 4, from the first run's lessons): a getter may not be applied in a `check` (refused: `unsupported_annotation`, record 0070 item 8), so the content checks of `main` became calls of helpers whose `requires` state the content (a failed content claim is a `precondition` error at the call line, not a `check`); the helpers `check_content_<k>` keep the instance and the value ; corrected after its first run (question 160, test-mutator report 7): the two errors at the getter's line were reported as expected, but so were three consequences of the same cause (the getter's broken element range): `postcondition` at `cnodes_cons`'s `ensures`, `termination` at `cnodes_dispose`'s loop and `precondition` of `check_content_1` at main's call (a test mistake: a twin has one cause and the errors it names); `cnodes_nil`, `cnodes_cons`, `cnodes_dispose`, the helper and `main` are removed, `use(n)` stays (with `ensures cnodes(n)`: a first rerun reported a leak at it); the getter's line (L21) and both expectations are unchanged
#include <cerastes.h>
#include <stdlib.h>

struct cnode {
  struct cnode *next;
  int value;
};

CERASTES_PREDICATE bool cnodes(struct cnode *n);

CERASTES_PURE cerastes_seq(unsigned char) cvals(struct cnode *n)
    CERASTES_REQUIRES(cnodes(n))
    CERASTES_DECREASES(cnodes(n))
{
  return cerastes_unfolding(cnodes(n), n == NULL ? cerastes_seq_empty(unsigned char) : cerastes_seq_concat(cerastes_seq_of(unsigned char, n->value), cvals(n->next)));  // <- here
}

CERASTES_PREDICATE bool cnodes(struct cnode *n)
{
  return n == NULL || (cerastes_owns_block(n) && cnodes(n->next));
}

void use(struct cnode *n)
    CERASTES_REQUIRES(cnodes(n))
    CERASTES_ENSURES(cnodes(n))
{
  (void)n;
}
