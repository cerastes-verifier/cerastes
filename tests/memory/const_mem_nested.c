// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` member inside a nested structure, and a `const` member of structure type whose own members are plain: both are `const` objects
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct pos {
  const int line;
  int col;
};

struct tok {
  struct pos at;
  const struct pos origin;
  int kind;
};

int main(void)
{
  struct tok t = {{1, 2}, {3, 4}, 5};
  t.at.col = 9;
  t.kind = 6;
  CERASTES_CHECK(t.at.line == 1 && t.at.col == 9 && t.origin.line == 3 && t.origin.col == 4);
  if (t.at.line != 1 || t.at.col != 9 || t.origin.line != 3 || t.origin.col != 4 || t.kind != 6) {
    return 1;
  }
  return 0;  // end
}
