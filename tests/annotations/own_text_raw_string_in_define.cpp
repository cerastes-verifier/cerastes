// expect: verified
// expect: native-ok
// mode: c++20
// Pins: question 842 (record 0076, "Amended by S18"): a raw string literal that holds a comment's opener, on a `#define` line above the include
#include <cerastes.h>
#define OWN_TEXT_UNSEEN_STR R"(" /* )"
#include "headers/own_text_api.h"

int cap(void)
{
  return 3;
}

int main(void)
{
  [[maybe_unused]] int v = cap();
  CERASTES_CHECK(v == 3);
  return 0;
}
// */
