// A system header (record 0075 item 10 (l): the fixture directory) whose pragma operators stand inside a macro at a place
// that shares one coordinate with the invocation: written as an argument on the invocation's line, and written in a body at
// the invocation's column.  Each is inside a macro all the same.
#define SF_SAME(x) x
SF_SAME(_Pragma("GCC diagnostic push"))
#define SF_POP _Pragma("GCC diagnostic pop")
               SF_POP
