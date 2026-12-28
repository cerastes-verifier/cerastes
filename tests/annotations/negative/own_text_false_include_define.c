// expect: rejected cerastes-unsupported_annotation @ L8
// expect: frontend-warning nested_comment @ L8
// mode: c23, c++20
// twin: tests/annotations/own_text_quote_literals.c
// Pins: question 842 (record 0076, "Amended by S18"): refused because two readings of the literal differ in a directive line (record 0076 item 25, "One reading"): in one, `# /*/` is a directive whose comment runs to the true include, which then stands below a `#define`
#include <cerastes.h>
#define OWN_TEXT_UNSEEN_Q 0'$' /* '
# /*/  // <- here
#define OWN_TEXT_CONFIG_CAP 4
# /* x */ include "../headers/own_text_configurable.h"

int cap(void)
{
  return 4;
}
