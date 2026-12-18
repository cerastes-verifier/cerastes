// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a pure function whose body names a string literal (read because a contract applies it): a literal block needs an implicit atom a pure function cannot hold; refused (M8)
// Pre-registered from record 0075 item 9 (M8) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (the base binary refuses it with this tag and line today; C1 may give a pure_function text, then the tag needs a decision)
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int pure_second(void)
{
  return "abc"[1];  // <- here
}

int user(void)
    CERASTES_REQUIRES(pure_second() == 98)
{
  return 0;
}
