/* The system fixture (record 0011 item 4 (i), question 1715): a function-like macro whose name holds a character outside ASCII and that
   pastes, used through an object-like macro. The front end spells the name `SYSFIX_NA_\u00e9` in its macro list, so that the
   lookups of rules (c) to (h) miss it */
#define SYSFIX_NA_é(v) v ## 8
#define SYSFIX_NA_FUNCTION (SYSFIX_NA_é(922337203685477580))
