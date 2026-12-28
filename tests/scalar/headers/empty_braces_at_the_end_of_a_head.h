// A verified header of empty_braces_that_hide_no_type.cpp: empty bodies, whose braces are pairs that the check behind the macro expansion finds at the end of a function's head (behind `)`, `noexcept`, a contract's `]` and a trailing return
// type). They stand here, not in the test, since an empty body has nothing to mutate; the test calls them.
#include <cerastes.h>

using Nil = void;

void behind_parentheses() {}
void behind_noexcept() noexcept {}
void behind_a_contract() CERASTES_REQUIRES(true) {}
auto behind_a_trailing_void() -> void {}
// a trailing return type in front of a body is judged by its name: `Nil` is a plain typedef of a verified file, and no computed alias in the program has that name (refused otherwise: negative/reject_empty_braces_of_a_computed_alias.cpp)
auto behind_a_trailing_alias() -> Nil {}
