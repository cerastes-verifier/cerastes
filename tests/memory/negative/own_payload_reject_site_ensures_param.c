// expect: rejected cerastes-unsupported_annotation @ L22
// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 4 and "Not built" (home M4.8; Audit P note 6): a block site over a PARAMETER in the `ensures` (`cerastes_owns_block(e)`) of a node with a payload, beside an instance of it in the `requires`: refused at the `ensures` (an instance in a `requires` beside a block site in the `ensures` is also 0069 item 4's refusal; the line is the same)
// Pre-registered from record 0073 item 4 and Audit P note 6 (probe r/r11_ensures_param_site.c), one rejection at the `ensures` (UNSURE: the tag and the line: which of the two rules names it), before any run . CORRECTED after the first run (question 160, classification (a), a prediction error in the count): the contract gets TWO refusals, one cause: the older rule at the `requires` ("an atom (`owns`, `reads`, `live`, a range or a block atom) beside an instance of a predicate in one contract ... M8, decision 0069 item 4") and the M4.8 site at the `ensures`; a new expect line shifts every line by one (the requires is now L22, the ensures L23)
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry {
  CERASTES_OWNING struct entry *next;
  CERASTES_OWNING struct record *rec;
  int key;
};

void touch_key(struct entry *e)
    CERASTES_REQUIRES((e == NULL || cerastes_owns_block(e)) && e != NULL)
    CERASTES_ENSURES(cerastes_owns_block(e))  // <- here
{
  e->key = 1;
}
