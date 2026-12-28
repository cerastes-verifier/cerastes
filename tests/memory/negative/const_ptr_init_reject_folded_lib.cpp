// expect: rejected cerastes-unsupported_expression @ L12
// mode: c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11 and record 0084: the folded choice rests on `sizeof(std::string)`, which differs between libraries
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration
#include <cerastes.h>
#include <stddef.h>
#include <string>

static const int K[3] = {1, 2, 3};
static const int K2[3] = {7, 8, 9};
static const int *gp = (sizeof(std::string) == 24) ? K : K2;  // <- here

int main()
{
  return gp == nullptr;
}
