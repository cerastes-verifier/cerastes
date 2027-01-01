# F-corpus-01, cause (seen, not tested by a change)

`src/driver/verify_main.cpp:757` (and `:761`): the list of the front end's C warnings that the driver makes errors
(`--diag_error=42,144,167,513,1162,1828,138`) has no #520 (an array initialized without braces), #925 (qualifiers on a
function type) or #951 (`main` not returning `int`), so EDG's leniency decides what a program is.
