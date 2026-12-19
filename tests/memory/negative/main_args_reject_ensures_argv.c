// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): an `ensures` of the entry that names argv (D2: the postcondition would read the array through the return-time lowering)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes. TAG IS A GUESS: unsupported_annotation as the sibling main_args_reject_ensures_atom.c (probed on the base); the brief said unsupported_declaration or the tag edg-backend-m's code gives: first-run correction with its reason if the code says otherwise FIRST-RUN CORRECTION (question 160), source only: the first run printed `overflow` at the result `same + argc - argc` (my arithmetic), now `return same;`; the pointer-comparison expectation is unchanged and was the only other error. FIRST-RUN CORRECTION (question 160), source only: the first run printed `overflow` at the result `same + argc - argc` (my arithmetic), now `return same;`; the pointer-comparison expectation is unchanged and was the only other error. FIRST-RUN CORRECTION (question 160), source only: the first run printed `overflow` at the result `same + argc - argc` (my arithmetic), now `return same;`; the pointer-comparison expectation is unchanged and was the only other error.
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
    CERASTES_ENSURES(r, argv[0] == NULL || r == 0)  // <- here
{
  return argv[argc] != NULL;
}
