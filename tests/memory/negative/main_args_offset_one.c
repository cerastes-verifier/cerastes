// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/memory/main_args_offset_zero.c
// Pins: 0075 item 17 ("a pointer equal to argv[i] plus an offset stays inside that block", the place rows unchanged): argv[0] + 1 may be past the one past the end of the argument string's block (its length is not modelled): out-of-bounds at the formation
// Audit M0 should-fix 2: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  if (argc > 0) {
    char *q = argv[0] + 1;  // <- here
    return q != NULL;
  }
  return argv[argc] != NULL;
}
