// expect: error out-of-bounds @ L14
// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/main_args_end.c
// Pins: 0075 item 17: argv[argc + 1] read (past the share argv[0 .. argc], guarded against the overflow of argc + 1, which has its own twin): the index may be outside the block (out-of-bounds) and the cell is not held (permission), the two merged errors of one read as in str_strlen_read_past.c
// Pre-registered from record 0075 item 17 (Part M), before any run: out-of-bounds and permission at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  CERASTES_CHECK(argv[argc] == NULL);
  if (argc < 2147483647) {
    return argv[argc + 1] == NULL;  // <- here
  }
  return 0;
}
