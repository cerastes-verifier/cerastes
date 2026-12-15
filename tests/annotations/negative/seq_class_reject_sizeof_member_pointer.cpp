// expect: rejected cerastes-sequence @ L17
// expect: rejected cerastes-sequence @ L22
// expect: rejected cerastes-sequence @ L27
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (Audit X note 4; home M8): `sizeof` of a type that names the class without being the class, in an ordinary function: a pointer to a member function of the class (`int (S::*)() const`), a pointer to a function taking and returning the class (`S (*)(S)`) and a pointer to a data member (`int S::*`) are refused by place, as `sizeof` of the class is
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: three rejections `cerastes-sequence`, one per function (audit-x/p/code6.cpp, code12.cpp, code14.cpp). Fails on frozen/x4 (all three verify there, audit note 4); expected refused from x5
#include <cerastes.h>
#include <stddef.h>

using S = cerastes::seq<int>;
typedef int (S::*member_function)() const;

int sizeof_member_function(void)
{
  return sizeof(member_function) > 0;  // <- here
}

int sizeof_function_pointer(void)
{
  return sizeof(S (*)(S)) > 0;  // <- here
}

int sizeof_data_member(void)
{
  return sizeof(int S::*) > 0;  // <- here
}
