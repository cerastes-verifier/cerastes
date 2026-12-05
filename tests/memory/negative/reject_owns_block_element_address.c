// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23, c++20
// twin: tests/memory/heap_block_then_load.c
// Pins: 0065 item 18 (an element is never the start of an allocation): `owns_block(&p[i])` in a contract is rejected at the annotation ("an element is never the start of an allocation"); the tag and the line are today's refusal's (fails closed today)
// Pre-registered from record 0065 item 18, before any run; UNSURE: the line of a multi-line contract (the annotation's own line is the marked one) and the tag, which today's refusal already gives (the re-pointed text is the change)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && cerastes_owns_block(&p[i]))  // <- here
{
}
