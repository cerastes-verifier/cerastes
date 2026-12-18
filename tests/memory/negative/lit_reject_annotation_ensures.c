// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/lit_subscript_const.c
// Pins: a literal in a postcondition (ensures r == "abc"[1]): item 10 lists code places only, so an annotation's literal is refused with its home M8 (it replaces the positive lit_annotation_subscript.c)
// Pre-registered from record 0075 item 9 (go-c1.md D6: a literal in an annotation, M8) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
int second(void)
    CERASTES_ENSURES(r, r == "abc"[1])  // <- here
{
  return 98;
}
