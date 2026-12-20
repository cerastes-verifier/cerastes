// expect: error out-of-bounds @ L13
// expect: error permission @ L13
// mode: c23, c++20
// The pointers of argv are known, the characters they point to are not: reading one fails.
// Derived from tests/memory/negative/main_args_local_read_chars.c and main_args_store_char.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  if (argc > 0) {
    return argv[0][0];
  }
  return 0;
}
// end::source[]
