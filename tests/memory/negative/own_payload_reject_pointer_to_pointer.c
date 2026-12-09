// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 and "Not built" (home M8): an owning member that points to a pointer: not one integer and not a plain structure: refused at the member
// Pre-registered from record 0073 item 1, one rejection at the member (UNSURE: the line, the tag), before any run . CORRECTED after the first run (question 160, classification (a), a prediction error in the line): the refusal is reported at the owning LINK `next` (L10), not at the offending member `cells`: `struct linked` is not a node because of member `cells`, a pointer that is not a pointer to a structure (M8, record 0073 item 1); the front end's one diagnostic, no second row
#include <cerastes.h>
#include <stdlib.h>

struct linked {
  CERASTES_OWNING struct linked *next;  // <- here
  CERASTES_OWNING int **cells;
};

int ident(int a)
{
  return a;
}
