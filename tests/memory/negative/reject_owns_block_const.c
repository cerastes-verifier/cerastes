// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/heap_consume.c
// Pins: 0047 item 4: owns_block of a pointer to const: 0040 item 2 rejects owns of a const place, and such a block could never be freed without a cast that drops the qualifier (audit N12).  Since record 0078 item 3 (S15, question 1522): the atom is accepted; `use` passes a `const` object, which gives no `write`
// Pre-registered from record 0047 item 4: rejected unsupported_annotation at the marked line (tag guessed: the nearest existing analogue); re-registered after audit round 1 (record 0047 item 4): audit N12
#include <cerastes.h>

void f(const int *p) CERASTES_REQUIRES(cerastes_owns_block(p));

void use(void)
{
  const int c = 1;
  f(&c);
}
