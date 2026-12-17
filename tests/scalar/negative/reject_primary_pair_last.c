// expect: rejected cerastes-line_directive_in_verify @ L9
// expect: rejected cerastes-line_directive_in_verify @ L14
// mode: c23, c++20
// twin: tests/scalar/if_else.c
// Pins: 0011 item 4 (question 634): a linemarker pair in the primary file whose closing marker is the file's last line (spelled with a name that is not the file's display name, so the front end records it as a directive of its own): the opener and the closing marker are each refused at their own line (9 and 14); before the fix the closing marker was reported one line early (13, the line before it: the lookup table's)
// Pre-registered from fix-design.md 1.7 (c) (probe p_pair_last: base reports the opener's line and a line that holds no directive, the walk reports the opener's and the closing marker's), before any run on the fixed binary: the pair's two lines. Correction after the first run on the prototype (question 160): the first expect line was L8 and is L9, because line 8 is blank and the opener is on line 9 (a miscount of mine, not a behaviour: the prototype and the frozen binary both report 9 and 14)
#include <cerastes.h>

# 1 "foo.h" 1
int primary_pair_last_x(int x)
{
  return x;
}
# 9 "primary_pair_last_other.c" 2
