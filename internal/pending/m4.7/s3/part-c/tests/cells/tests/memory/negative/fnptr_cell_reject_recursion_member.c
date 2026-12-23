// expect: rejected cerastes-function_pointer_recursion @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_self_struct.c
// Pins: record 0076 item 7: a function converted into a member that it calls: refused at the conversion on the cycle
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct node {
  int (*walk)(const struct node *n);
};

static int walk(const struct node *n)
    CERASTES_REQUIRES(cerastes_reads(n->walk))
    CERASTES_ENSURES(r, cerastes_reads(n->walk))
{
  if (n->walk != NULL) {
    return n->walk(n);
  }
  return 0;
}

int use(void)
{
  struct node a = {walk};  // <- here
  return walk(&a);
}
