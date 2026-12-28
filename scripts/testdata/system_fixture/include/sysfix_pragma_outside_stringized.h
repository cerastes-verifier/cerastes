// A system header (record 0075 item 10 (l): the fixture directory) whose pragma operator stands outside every macro, with
// operator and operand all its own, the operand made by a macro.  Since version 2 of the events (record 0084) the event's
// chain holds that macro.
#define SF_QUOTE(x) #x
_Pragma(SF_QUOTE(GCC ivdep))
