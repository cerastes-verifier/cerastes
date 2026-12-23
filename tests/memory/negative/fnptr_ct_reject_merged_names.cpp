// expect: rejected cerastes-unsupported_declaration @ L17
// expect: rejected cerastes-unsupported_declaration @ L33
// expect: rejected cerastes-unsupported_declaration @ L54
// expect: rejected cerastes-unsupported_declaration @ L65
// expect: rejected cerastes-unsupported_declaration @ L75
// twin: tests/memory/fnptr_ct_names.cpp
// Pins: record 0076 item 12 (question 735): a contract type beside another function typedef or alias of the same name and function type is refused at the second: merged by two using-declarations, by two using-directives, by a plain typedef and a using-declaration, merged by nothing (an alias), and at block scope
#include <cerastes.h>

namespace a1
{
typedef int by_declarations(int x) CERASTES_ENSURES(r, r >= 0);
} // namespace a1

namespace b1
{
typedef int by_declarations(int x) CERASTES_ENSURES(r, r >= 1);  // <- here
} // namespace b1

namespace m1
{
using a1::by_declarations;
using b1::by_declarations;
} // namespace m1

namespace a2
{
typedef int by_directives(int x) CERASTES_ENSURES(r, r >= 0);
} // namespace a2

namespace b2
{
typedef int by_directives(int x);  // <- here
} // namespace b2

namespace m2
{
using namespace a2;
using namespace b2;

bool take(by_directives *p)
{
  return p != nullptr;
}
} // namespace m2

namespace a3
{
typedef int beside_using(int x) CERASTES_ENSURES(r, r >= 0);
} // namespace a3

namespace m3
{
typedef int beside_using(int x);  // <- here
using a3::beside_using;
} // namespace m3

namespace a4
{
typedef int never_merged(int x) CERASTES_ENSURES(r, r >= 0);
} // namespace a4

namespace b4
{
using never_merged = int(int);  // <- here
} // namespace b4

namespace a5
{
typedef int in_a_block(int x) CERASTES_ENSURES(r, r >= 0);
} // namespace a5

bool block()
{
  typedef int in_a_block(int x);  // <- here
  in_a_block *p = nullptr;
  return p == nullptr;
}
