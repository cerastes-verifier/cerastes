// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_self_struct.c
// Pins: record 0076 item 9, question 746: a fence of this row, refused until the predicate's commit: the structure that a list node's `owning` payload points to holds a callback
#include <cerastes.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct ops *payload;  // <- here
};

int use(void)
{
  [[maybe_unused]] struct node n = {NULL, NULL};
  return 0;
}
