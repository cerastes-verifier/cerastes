// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L37
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603): each of the sixteen names is refused, one report at its first place (a second use of one adds none): a name dropped from the list loses its line
#include <cerastes.h>

using t0 = __add_lvalue_reference(int);  // <- __add_lvalue_reference
using t1 = __add_pointer(int);  // <- __add_pointer
using t2 = __add_rvalue_reference(int);  // <- __add_rvalue_reference
using t3 = __decay(int);  // <- __decay
using t4 = __make_signed(int);  // <- __make_signed
using t5 = __make_unsigned(int);  // <- __make_unsigned
using t6 = __remove_all_extents(int);  // <- __remove_all_extents
using t7 = __remove_const(int);  // <- __remove_const
using t8 = __remove_cv(int);  // <- __remove_cv
using t9 = __remove_cvref(int);  // <- __remove_cvref
using t10 = __remove_extent(int);  // <- __remove_extent
using t11 = __remove_pointer(int*);  // <- __remove_pointer
using t12 = __remove_reference(int);  // <- __remove_reference
using t13 = __remove_reference_t(int);  // <- __remove_reference_t
using t14 = __remove_restrict(int);  // <- __remove_restrict
using t15 = __remove_volatile(int);  // <- __remove_volatile
using again = __decay(int);

int f(void)
{
  return 0;
}
