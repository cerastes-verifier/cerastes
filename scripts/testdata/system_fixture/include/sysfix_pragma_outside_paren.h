// A system header (record 0075 item 10 (l): the fixture directory) whose pragma operator stands outside every macro, with
// the parenthesized operand made by one macro.
#define SF_QUOTE(x) #x
#define SF_PARENTHESIZED (SF_QUOTE(GCC ivdep))
_Pragma SF_PARENTHESIZED
