// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8): `cerastes_owns_block(o->in)` where `in` is a plain pointer to a stack: a block site through a load
// Pre-registered from record 0071 item 4, before any run; one rejection at the second atom; UNSURE: an earlier rule of 0054 may fire first at the same line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct outer {
  struct stack *in;
};

void touch(struct outer *o)
    CERASTES_REQUIRES(cerastes_owns_block(o) && cerastes_owns_block(o->in))  // <- here
{
  (void)o;
}
