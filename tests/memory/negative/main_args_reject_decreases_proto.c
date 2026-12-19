// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (re-read M2 should-fix 1; home M8): a measure on the entry's prototype (`CERASTES_DECREASES(argc)`) is refused by the encoder at the PROTOTYPE's clause (L9), with the measure's own text; the checker's backstop (the text of the parameterless entry's marker test) would print the definition's line (L11). The sibling main_args_reject_decreases.c has the measure on the definition, where the encoder's refusal and the backstop print the same tag and line
// Pre-registered from probes of frozen/m (backstop: unsupported_expression at the definition, L11) and frozen/m2 (encoder: unsupported_expression at the prototype, L9; one error), both before this file existed: rejected at the marked line, both modes.
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv) CERASTES_DECREASES(argc);  // <- here

int main(int argc, char **argv)
{
  return argc - argc;
}
