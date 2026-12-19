// expect: error out-of-bounds @ L13
// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 ("the argument strings are not modelled", Audit M0 should-fix 2): argv[0][0] = 'x' after argc > 0: the cell is not held (permission) and the block's length is not known (out-of-bounds), as the read of main_args_local_read_chars.c; no write of a string on any reachable path
// Audit M0 should-fix 2: out-of-bounds and permission at the marked line (the audit and the record say permission; the bound row of a write through a pointer of unknown block is the read's)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  if (argc > 0) {
    argv[0][0] = 'x';  // <- here
  }
  return argc;
}
