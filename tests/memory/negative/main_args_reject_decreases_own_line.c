// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (re-read M2 should-fix 1; home M8): a measure on the entry's definition, on a line of its own after the declarator (`CERASTES_DECREASES(argc)`), is refused by the encoder at the CLAUSE's line (L10); the checker's backstop would print the declaration's line (L9). The sibling main_args_reject_decreases.c has the measure on the declaration's line, where the two coincide
// Pre-registered from probes of frozen/m (backstop: unsupported_expression at the declaration, L9) and frozen/m2 (encoder: unsupported_expression at the clause, L10; one error), both before this file existed: rejected at the marked line, both modes.
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
    CERASTES_DECREASES(argc)  // <- here
{
  return argc - argc;
}
