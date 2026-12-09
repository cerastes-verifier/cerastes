// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 and "Not built" (home M8): a payload whose structure has an owning member: `struct inner` owns an `int *`, so the node's `in` member is no payload (the pointee is not a plain structure) and no link (the pointee is no node): refused at the member `in`
// Pre-registered from record 0073 item 1 (every other pointee is refused at the owning member with its home), one rejection at the member (UNSURE: the line, and the tag), before any run
#include <cerastes.h>
#include <stdlib.h>

struct inner {
  CERASTES_OWNING int *p;
  int x;
};

struct holder {
  CERASTES_OWNING struct holder *next;
  CERASTES_OWNING struct inner *in;  // <- here
};

int ident(int a)
{
  return a;
}
