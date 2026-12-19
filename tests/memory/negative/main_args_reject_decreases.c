// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (Audit M should-fix 1; home M8): a measure on the entry with arguments (`CERASTES_DECREASES(argc)`) is refused at the clause with its own text, as the parameterless entry's is (the base accepted it as an ordinary function; frozen/m reached the checker's backstop with a false text)
// Audit M should-fix 1: rejected at the marked line, both modes. FIRST-RUN CORRECTION (question 160): the tag was registered `contract_on_main` as a guess; frozen/m2 (edg-backend-m2 report 1) refuses the measure with `cerastes-unsupported_expression` (text: a measure on the entry function 'main'), as the parameterless entry's measure is: only the tag changed, line and verdict as registered
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv) CERASTES_DECREASES(argc)  // <- here
{
  return argv[argc] != NULL;
}
