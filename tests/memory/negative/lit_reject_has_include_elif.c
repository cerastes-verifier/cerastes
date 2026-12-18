// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: `#elif __has_include("...")` after a condition that is false: the operator is found wherever the text writes it, an #elif included: a condition on which files exist on the machine that verifies, which a proof must not state (record 0075 item 10 (h), question 642): the operator in a program's own file is refused at its line, tag cerastes-unsupported_expression, in both modes (a pasted form such as `#define H(x) __has_##x` is refused from the front end's macro invocation records: record 0075 item 10 (l), question 647, lit_reject_has_include_pasted.c). System and library files are not scanned: the system headers that use it stay accepted (lit_has_include_system.cpp)
// Pre-registered from record 0075 item 10 (h), question 642 (probe h1.c's #elif) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (edg-backend-c3's report 2: probes h1.c, h3.cpp; run first on frozen/c1c)
#include <cerastes.h>
#include <stddef.h>
#if 0
int f(void) { return 1; }
#elif __has_include("../headers/lit_embed_data.bin")  // <- here
int f(void) { return 2; }
#else
int f(void) { return 3; }
#endif
