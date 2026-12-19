// expect: error lifetime @ L16
// mode: c23, c++20
// twin: tests/memory/main_args_end.c
// Pins: 0075 item 17 (premise of the ARGV_LIVE argument; Audit M0 should-fix 2): a pointer to a block-scope array, tested (`p == NULL`) after the scope ended, in the entry: `lifetime`, the disjunct is not provable of a local block
// Audit M0 should-fix 2: lifetime at the marked line, one error
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int *p = NULL;
  {
    int b[2] = {0, 1};
    p = b;
  }
  return p == NULL;  // <- here
}
