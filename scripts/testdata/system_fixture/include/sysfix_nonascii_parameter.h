/* The system fixture (record 0011 item 4 (i), question 1715): a macro's parameter whose name holds a character outside ASCII (the macro's
   own name is ASCII). Every compiler reads this one as the front end does: the rule refuses it all the same */
#define SYSFIX_NA_ID(é) é
#define SYSFIX_NA_PARAMETER SYSFIX_NA_ID(1)
