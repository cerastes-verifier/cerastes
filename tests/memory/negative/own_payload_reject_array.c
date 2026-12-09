// expect: rejected cerastes-unsupported_declaration @ L12
// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 and "Not built" (home M8): an owning member whose pointee is an array: no payload (one integer type or one plain structure) and no link: refused at the member
// Pre-registered from record 0073 item 1, one rejection at the member (UNSURE: the line, the tag, and whether the member rule or the front end's own annotation check says it), before any run . CORRECTED after the first run (question 160, classification (a), a prediction error in the line and count): the refusal is reported at the owning LINK `next` (`struct tabled` is not a node because of member `table`: M8, record 0073 item 1) AND a second diagnostic at the member `table` itself, `cerastes-unsupported_declaration` (a pointer to a type other than bool, an integer, an enumeration or a verified struct: decision 0043 item 2): two rejections, one cause; a new expect line shifts every line by one
#include <cerastes.h>
#include <stdlib.h>

struct tabled {
  CERASTES_OWNING struct tabled *next;
  CERASTES_OWNING int (*table)[4];  // <- here
};

int ident(int a)
{
  return a;
}
