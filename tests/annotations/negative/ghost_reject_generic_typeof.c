// expect: rejected cerastes-ghost @ L13
// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 (b) and 18 (Audit E, SF2: auditor-report-1.md, probes audit-e/u01_sizeof.c, k04_typeof.c): ghost code inside a statement expression in the unselected arm of a `_Generic` and in a `typeof` (unevaluated contexts; C23)
// Pre-registered from record 0074 (Part G), before any run and Audit E: 2 rejections `ghost` at the marked lines (EDG accepts the ghost local where item 13 (b) does not allow it; the sweep refuses it today with the text that names Part G, and Part G must refuse it with `ghost`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  int m = _Generic(x, int: 1, default: ({ CERASTES_GHOST(int h = 0); 2; }));  // <- here
  typeof(({ CERASTES_GHOST(int q = 0); 3; })) lv = 0;  // <- here2
  return x + m + lv;
}
