// expect: error lifetime @ L17
// mode: c23, c++20
// twin: tests/memory/main_args_end.c
// Pins: 0075 item 17 (premise of the ARGV_LIVE argument; Audit M0 should-fix 2): in the entry, whose use rows carry `|| ARGV_LIVE(block_of(p))`, a test of a heap pointer (`p == NULL`) after its free is still `lifetime`: the disjunct is not provable of a freed block
// Audit M0 should-fix 2: lifetime at the marked line, one error
#include <cerastes.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 2;
  }
  *p = argc;
  free(p);
  return p == NULL;  // <- here
}
