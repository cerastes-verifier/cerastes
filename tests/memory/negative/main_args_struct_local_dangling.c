// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the scope-exit exhale of a block-scope structure whose members are a `char *` and an `int` (the shape of main_args_struct_freed.c's `y`) in an entry with arguments: the address of the member `y.k` outlives the block, so the read `*q` has no permission once the exhale has taken the structure: one permission error at the read; without the exhale the program would verify
// Pre-registered from record 0075 item 17 (Part M), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>

struct S {
  char *p;
  int k;
};

int main(int argc, char **argv)
{
  int *q = NULL;
  (void)argc;
  (void)argv;
  {
    struct S y;
    y.p = NULL;
    y.k = 1;
    q = &y.k;
  }
  return *q;  // <- here
}
