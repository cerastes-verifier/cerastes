// expect: rejected cerastes-ghost @ L15
// expect: rejected cerastes-ghost @ L21
// expect: rejected cerastes-ghost @ L27
// expect: rejected cerastes-ghost @ L34
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 (b) and 18 (Audit E, SF2: auditor-report-1.md, probes audit-e/u01_sizeof.c, a04_inarray_bound.c, a06_static_init.c): ghost code inside a GNU statement expression of a real function, in four contexts that each run or size something: an initializer, `sizeof`, an array bound, a `static` local's initializer. Not directly in a block of the function's body, so item 13 (b) refuses it
// Pre-registered from record 0074 (Part G), before any run and Audit E: 4 rejections `ghost` at the marked lines (EDG accepts the ghost local where item 13 (b) does not allow it; the sweep refuses it today with the text that names Part G, and Part G must refuse it with `ghost`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  int k = ({ CERASTES_GHOST(int g = 0); 3; });  // <- here
  return x + k;
}

int h(int x)
{
  int n = sizeof(({ CERASTES_GHOST(int g = 0); 0; }));  // <- here2
  return x + n;
}

int a(int x)
{
  int arr[sizeof(({ CERASTES_GHOST(int g = 0); 0; }))];  // <- here3
  arr[0] = 1;
  return x + arr[0];
}

int s(int x)
{
  static int init = sizeof(({ CERASTES_GHOST(int g = 0); 0; }));  // <- here4
  return x + init;
}
