// expect: rejected cerastes-unsupported_declaration @ L8
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): a bodiless declaration of main with another parameter list (`int main(long argc);`): refused as a definition is (a verdict that depended on whether a body exists would be a rule nobody could state)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes
#include <cerastes.h>

int main(long argc);  // <- here

int other(int a)
{
  return a;
}
