// A system header (record 0075 item 10 (l): the fixture directory) that runs the pragma operator as libc++'s
// `_LIBCPP_CLANG_DIAGNOSTIC_IGNORED` does (<__config>): macros build the operand, and the front end expands them after it has
// recorded the operator's event (record 0074, "What the chain does not cover"). A program macro named `ignored` is expanded
// there.
#define SF_STR2(x) #x
#define SF_STR(x) SF_STR2(x)
#define SF_IGNORED(str) _Pragma(SF_STR(clang diagnostic ignored str))
SF_IGNORED("-Wunused-variable")
