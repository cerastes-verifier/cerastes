// expect: rejected cerastes-unsupported_annotation @ L16
// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_link_member.c
// Pins: 0071 item 1: every other member of a list node must be one a read predicate's pointee may hold (0070 item 1: integers, enumerations, `bool`, pointers to a structure): a pointer to `int`, a by-value structure and an array each make the node no list node, so its owning `next` is refused, naming M8 (0071 item 1's last sentence)
// Pre-registered from record 0071 item 1 and the Part A briefing's answer 3, before any run; three rejections, one per structure, each `unsupported_annotation` at its owning member `next`, naming M8
#include <cerastes.h>

struct pair {
  int a;
  int b;
};

struct with_pointer {
  CERASTES_OWNING struct with_pointer *next;  // <- here
  int *aux;
};

struct with_struct {
  CERASTES_OWNING struct with_struct *next;  // <- here
  struct pair p;
};

struct with_array {
  CERASTES_OWNING struct with_array *next;  // <- here
  int a[2];
};

int ident(int a)
{
  return a;
}
