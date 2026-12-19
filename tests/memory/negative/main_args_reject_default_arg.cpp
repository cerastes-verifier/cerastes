// expect: rejected cerastes-unsupported_declaration @ L7
// twin: tests/memory/main_args_nullptr.cpp
// Pins: Audit M0 should-fix 3 (a refusal with no pinned test; a deviation from the record's list, home M8): a default argument of main (C++ only)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line (c++20)
#include <cerastes.h>

int main(int argc = 1, char **argv = nullptr)  // <- here
{
  return argv == nullptr;
}
