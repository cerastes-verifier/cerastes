// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 1 (home M4.5f5): a structure with two owning members of its own type is a tree, not a list node: its second owning member is `unsupported_annotation` at that field, naming M4.5f5 (the build reports only the second)
// Pre-registered from record 0071 item 1, before any run; two rejections, one per owning member (each closes a cycle: the structure is not a list node); UNSURE: whether the first member is accepted and only the second reported (question 3 of the report) First-run correction (question 160): the build reports only the second member; record 0071 item 1 decides it ("a second owning member of `S`" is refused at the field that closes the cycle), against the first registration's two errors (answer 2 of the briefing; the record wins); the expect line moves from L11 to L10 with the removed expect line.
#include <cerastes.h>

struct node {
  CERASTES_OWNING struct node *left;
  CERASTES_OWNING struct node *right;  // <- here
  int value;
};

int ident(int a)
{
  return a;
}
