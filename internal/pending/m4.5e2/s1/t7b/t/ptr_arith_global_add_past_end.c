// expect: error out-of-bounds @ L14
// expect: error out-of-bounds @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_arith_global.c
// Pins: 0065 item 2 (Flips A: the program of the retired row of global_array_reject_expressions.c L37, with the bound loosened by one): g + i with i == 5 on four elements is more than one past the end: out-of-bounds; and q + 5 for q = g on four elements: out-of-bounds. (The address constant g + 5, question 474, is not here: the front end warns #170-D, pointer points outside of underlying object, at a constant offset past the end, and a verified or error test may list only the warning tags of VERIFY_WARNING_TAGS (today assign_where_compare_meant); the form is a question for the orchestrator, first run, question 160.)
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int *plus(int i)
    CERASTES_REQUIRES(0 <= i && i <= 5)
{
  return g + i;  // <- here
}

int *local_past_end(void)
{
  int *q = g;
  return q + 5;  // <- here
}
