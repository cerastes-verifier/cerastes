// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_internal.c
// Pins: record 0076 item 12 (M8): `main` declared through a contract type, before its plain definition: the contract is not dropped
#include <cerastes.h>

typedef int program_fn(void)
    CERASTES_ENSURES(r, r == 0);

program_fn main;  // <- here

int main(void)
{
  return 1;
}
