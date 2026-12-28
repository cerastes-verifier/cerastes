// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 842 (record 0076, "Amended by S18"): a blank between the number and the quote, the way out of a line that reads in two ways: every reading sees one literal
#include <cerastes.h>
#define OWN_TEXT_UNSEEN_Q 0 '$ /* '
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
