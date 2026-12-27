// A system header (record 0075 item 10 (l): the fixture directory) that runs the pragma operator as libc++'s
// `_LIBCPP_CLANG_DIAGNOSTIC_IGNORED` does (<__config>): macros build the operand. Since version 2 of the preprocessing
// events (record 0084, E) they stand in the operator's event's chain with the macro that holds the operator, and so does a
// program macro named `ignored`, which is expanded there.
#define SF_STR2(x) #x
#define SF_STR(x) SF_STR2(x)
#define SF_IGNORED(str) _Pragma(SF_STR(clang diagnostic ignored str))
SF_IGNORED("-Wunused-variable")
