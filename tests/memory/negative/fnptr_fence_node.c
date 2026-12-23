// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_self_struct.c
// Pins: record 0076 item 9, question 746: a fence of this row, refused until the predicate's commit: a list node that holds a callback
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  int (*cb)(int);  // <- here
};

int use(void)
{
  [[maybe_unused]] struct node n = {NULL, NULL};
  return 0;
}
