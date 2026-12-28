// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (b): mutable pointer globals to a `const` scalar and a `const` structure
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in both modes; `K` kept out of a use: UNSURE whether an unused `const` array draws a warning
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

static const int N = 5;
static const struct S V = {3, 4};

static const int *gn = &N;
static const struct S *gv = &V;

int main(void)
{
  int a = *gn;
  int b = gv->x;
  int c = gv->y;
  CERASTES_CHECK(a == 5 && b == 3 && c == 4);
  return a + b + c - 12;
}
