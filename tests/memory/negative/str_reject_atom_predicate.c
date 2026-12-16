// expect: rejected cerastes-predicate @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A7, home M8): an atom in a predicate's body is refused; the refusal is the existing predicate reader's (tag predicate, at the predicate's declaration: its body is cerastes_string, not cerastes_owns_block(p)), not a string one
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the atom's line
// Pre-run correction (edg-backend-b3 report 1, probe by the test-mutator-b2, question 160): the file held no function with a body, so a predicate body was never read ("nothing to verify"); a user function that uses the predicate in its requires is added, and the pin names the tag and the line the encoder gives (cerastes-predicate at the declaration, L10); any other tag is a fail-closed refusal that needs a decision
#include <cerastes.h>
#include <stddef.h>

CERASTES_PREDICATE bool str_pred(char *s)  // <- here
{
  return cerastes_string(s);
}

size_t str_pred_user(char *s)
    CERASTES_REQUIRES(str_pred(s))
{
  (void)s;
  return 0;
}
