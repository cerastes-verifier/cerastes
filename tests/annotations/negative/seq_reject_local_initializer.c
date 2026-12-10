// expect: rejected cerastes-spec_call_in_code @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (a sequence expression in code is `spec_call_in_code`): an ordinary local whose initializer is a sequence operation: the initializer is a call of a specification function in code, which the front end refuses before the back end can refuse the declaration
// Split from seq_reject_local.c before its first run (question 160, edg-backend report 5): the line `cerastes_seq(int) s = cerastes_seq_empty(int);` gives `spec_call_in_code`, not `sequence`; the declaration forms that give `sequence` are in seq_reject_local.c
#include <cerastes.h>
#include <stddef.h>

void local_sequence(void)
{
  cerastes_seq(int) s = cerastes_seq_empty(int);  // <- here
  (void)s;
}
