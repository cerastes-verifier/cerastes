// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23
// c-only: `_Noreturn` is C's keyword
// twin: tests/memory/own_text_structure_plain_member.c
// Pins: question 1718 (record 0076, "Amended by S18", item 27): a function type behind a member of the header's structure takes the structure by value, reached from a `_Noreturn` function without an annotation
#include "../headers/own_text_structure_noreturn_member.h"
#include <stdlib.h>

struct widget {  // <- here
  long a;
};

_Noreturn void ops_run(struct widget_ops *o)
{
  exit(0);
}
